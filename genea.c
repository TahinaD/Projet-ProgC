#include <stdio.h>
#include <stdlib.h>
#include "genea.h"
#include "identite.h"

// Arbre généalogique
struct sArbre
{
struct sFiche * pPremiere ; // Adresse de la première fiche
struct sFiche * pDerniere ; // Adresse de la dernière fiche
};

// Fiche associée à chaque individu présent dans l’arbre
struct sFiche
{
tIdentite Identite ; // Accès aux informations de l’identité de la personne
struct sFiche * pPere ; // Adresse de la fiche du père
struct sFiche * pMere ; // Adresse de la fiche de la mère
struct sFiche * pSuivante ; // Adresse de la fiche suivante
};

tArbre ArbreCreer(void) {
    tArbre arbre = malloc(sizeof(struct sArbre));
    if (arbre == NULL) //retourne NULL s'il y a un problème d'allocation mémoire
        return NULL;
    arbre->pPremiere = NULL;
    arbre->pDerniere = NULL;
    return arbre;
}

void ArbreAfficher(tArbre Arbre) {
    struct sFiche *personne = Arbre->pPremiere; //initialise un pointeur de structure Fiche sur la première fiche de l'arbre
    while (personne != NULL) { //parcours l'arbre dans l'ordre jusqu'à la dernière fiche incluse
        IdentiteAfficher(personne->Identite); //affiche l'identite de la personne
        
        printf("\n\tPère : ");
        if ((personne->pPere) == NULL) //si le père est inconnu, affiche "inconnu"
            printf("inconnu");
        else //sinon l'identite du père est affichée
            IdentiteAfficher(personne->pPere->Identite);
        printf("\n");
        
        printf("\tMère : ");
        if ((personne->pMere) == NULL) //si la mère est inconnue, affiche "inconnue"
            printf("inconnue");
        else //sinon l'identite de la mère est affichée
            IdentiteAfficher(personne->pMere->Identite);
        printf("\n");
        personne = personne->pSuivante; //passe à la fiche suivante
    }
}

void ArbreAjouterPersonne(tArbre Arbre, tIdentite Identite) {
    struct sFiche *personne = malloc(sizeof(struct sFiche)); //alloue une structure Fiche
    if (personne == NULL) //affiche un message d’erreur s'il y a un problème d'allocation mémoire
        fprintf(stderr,"Problème d'allocation mémoire.\n");
    personne->Identite = Identite;
    personne->pPere = NULL;
    personne->pMere = NULL;
    personne->pSuivante = NULL;

    if (Arbre->pPremiere == NULL) { //si l'arbre est vide, on ajoute la fiche en début et fin de l'arbre
        Arbre->pPremiere = personne;
        Arbre->pDerniere = personne;
    }
    else { //sinon elle est ajoutée à la fin et devient la dernière fiche
        Arbre->pDerniere->pSuivante = personne;
        Arbre->pDerniere = personne;
    }
}

void ArbreLiberer(tArbre Arbre) {
    struct sFiche *personne; //crée un pointeur de structure Fiche
    while (Arbre->pPremiere != NULL) {
        personne = Arbre->pPremiere->pSuivante; //pointe sur la deuxième fiche pour la conserver
        IdentiteLiberer(Arbre->pPremiere->Identite); 
        free(Arbre->pPremiere); //libère l'espace occupée par la première fiche
        Arbre->pPremiere = personne; //déplace la première fiche à celle pointée
    }
    free(Arbre);
}

tArbre ArbreLirePersonnesFichier(char Fichier[]) {
    FILE *f;
    f = fopen(Fichier,"rt");
    if (f == NULL) { //retourne NULL si le fichier est vide.
        fclose(f);
        return NULL;
    }

    tArbre arbre = ArbreCreer();
    tIdentite id = IdentiteLiref(f); //lit la première identite
    while (!feof(f)) {
        ArbreAjouterPersonne(arbre, id); //ajoute la personne avec son identite dans l'arbre
        id = IdentiteLiref(f); //lit la prochaine identite
    }
    IdentiteLiberer(id);
    fclose(f);
    return arbre;
}

void ArbreAjouterLienParente(tArbre Arbre, int IdEnfant, int IdParent, char Parente) {
    struct sFiche *personne = Arbre->pPremiere; //initialise un pointeur de structure Fiche sur la première fiche de l'arbre
    struct sFiche *enfant = NULL;
    struct sFiche *parent = NULL;

    while ((personne != NULL)) { //parcours l'arbre dans l'ordre jusqu'à la dernière fiche incluse
        tIdentite id = personne->Identite;
        if (IdentiteIdentifiant(id) == IdEnfant) {
            enfant = personne;
        }
        else if (IdentiteIdentifiant(id) == IdParent) {
            parent = personne;
        }
        personne = personne->pSuivante; //passe à la fiche suivante
    }
    
    if ((enfant == NULL) || (parent == NULL)) //affiche un message d’erreur si l'enfant ou le parent n'est pas présent dans l'arbre
        fprintf(stderr,"Fiche enfant ou parent manquant.\n");
    if (Parente == 'P')
        enfant->pPere = parent;
    if (Parente == 'M')
        enfant->pMere = parent;
}

int ArbreLireLienParentef(FILE *f, int *pIdEnfant, int *pIdParent, char *pParente) {
    if (f == NULL) //retourne 0 si le fichier est vide
        return 0;
    
    long position = ftell(f); //sauvegarde la position actuelle
    
    char c = fgetc(f); //lit le prochain caractère
    if ((c == '\n') || (c == EOF)) //retourne NULL si la ligne est vide ou la fin du fichier est atteinte
        return 0;
    else //retourne à la position mémorisée sinon
        fseek(f, position, SEEK_SET);

    fscanf(f,"%d", pIdEnfant);

    fgetc(f);
    position = ftell(f); //sauvegarde la position actuelle
    c = fgetc(f); //lit le prochain caractère
    if ((c == '\n') || (c == EOF))
        return 0;
    else
        fseek(f, position, SEEK_SET);

    fscanf(f,"%d", pIdParent);

    fgetc(f);
    position = ftell(f);
    c = fgetc(f);
    if ((c == '\n') || (c == EOF))
        return 0;
    else
        fseek(f, position, SEEK_SET);

    fscanf(f,"%c", pParente);
    
    fgetc(f);

    return 1;
}

tArbre ArbreLireLienParenteFichier(tArbre Arbre, char Fichier[]) {
    FILE *f;
    f = fopen(Fichier,"rt");

    int pIdEnfant, pIdParent;
    char pParente;

    ArbreLireLienParentef(f, &pIdEnfant, &pIdParent, &pParente); //lit le premier lien de parenté
    while (!feof(f)) {
        ArbreAjouterLienParente(Arbre, pIdEnfant, pIdParent, pParente); //ajoute le lien de parenté dans l'arbre
        ArbreLireLienParentef(f, &pIdEnfant, &pIdParent, &pParente); //lit le prochaine lien de parenté
    }

    fclose(f);

    return Arbre;
}

void ArbreEcrireGV(tArbre Arbre, char Fichier[]) {
    FILE *f;
    f = fopen(Fichier,"wt");

    struct sFiche *personne = Arbre->pPremiere;
    tIdentite id = personne->Identite;

    fputs("digraph {\n\trankdir=\"BT\";\n\n",f); //ligne 1, 2 et 3
    fputs("\tnode [shape=box,color=blue,fontname=\"Arial\",fontsize=10];\n",f); //ligne 4


    while ((personne != NULL)) { //description des noeuds représentant les hommes
        id = personne->Identite;
        if (IdentiteSexe(id) == 'M')
            fprintf(f,"\t%d [label=\"%s\\n%s\\n%s\"];\n", IdentiteIdentifiant(id), IdentiteNom(id), IdentitePrenom(id), IdentiteDateNaissance(id));
        personne = personne->pSuivante;
    }

    fputs("\n\tnode [color=green];\n",f); //ligne 8
    
    
    personne = Arbre->pPremiere;
    while ((personne != NULL)) { //description des noeuds représentant les femmes
        id = personne->Identite;
        if (IdentiteSexe(id) == 'F')
            fprintf(f,"\t%d [label=\"%s\\n%s\\n%s\"];\n", IdentiteIdentifiant(id), IdentiteNom(id), IdentitePrenom(id), IdentiteDateNaissance(id));
        personne = personne->pSuivante;
    }
    
    fputs("\n\tedge [dir=none];\n",f); //ligne 12

    personne = Arbre->pPremiere;
    tIdentite id_p = NULL;
    tIdentite id_m = NULL;
    

    while ((personne != NULL)) { //description des arcs représentant les liens de parentés
        id = personne->Identite;
        if (personne->pPere != NULL) { //si le père est connu
            id_p = personne->pPere->Identite;
            fprintf(f,"\t%d -> %d;\n", IdentiteIdentifiant(id), IdentiteIdentifiant(id_p)); //le lien de parenté est écrit dans le fichier
        }
        if (personne->pMere != NULL) { //si la mère est connue
            id_m = personne->pMere->Identite;
            fprintf(f,"\t%d -> %d;\n", IdentiteIdentifiant(id), IdentiteIdentifiant(id_m)); //le lien de parenté est écrit dans le fichier
        }
        personne = personne->pSuivante;
    }

    fputc('}',f); //dernière ligne
    
    fclose(f);
}

void ArbreAfficherAscendants(tArbre Arbre, int Identifiant) {
    struct sFiche *personne = Arbre->pPremiere;
    struct sFiche *descendant = NULL;
    tIdentite id = NULL;

    while (personne != NULL) { //recherche la personne dont le champ Identifiant de la structure Identite correspond
        id = personne->Identite;
        if (IdentiteIdentifiant(id) == Identifiant)  
            descendant = personne;
        personne = personne->pSuivante;
    }

    if (descendant == NULL) //affiche un message d’erreur si la personne n'est pas présente dans l'arbre
        fprintf(stderr,"Fiche descendant manquant.\n");


    void ArbreAfficherAscendantsRecursif(struct sFiche *Descendant, int Niveau) { //fonction récursive locale affichant les ascendants de la personne passée en paramètre
        IdentiteAfficher(Descendant->Identite);
        struct sFiche *AscendantP = Descendant->pPere;
        struct sFiche *AscendantM = Descendant->pMere;
        
        if (AscendantP != NULL) { //si le père est connu
            printf("\n");
            for (int i = 0; i <= Niveau; i++)
                printf("\t");
            printf("Père : ");
            ArbreAfficherAscendantsRecursif(AscendantP, Niveau + 1); //appelle la fonction avec le père en paramètre
        }

        if (AscendantM != NULL) { //si la mère est connue
            printf("\n");
            for (int i = 0; i <= Niveau; i++)
                printf("\t");
            printf("Mère : ");
            ArbreAfficherAscendantsRecursif(AscendantM, Niveau + 1); //appelle la fonction avec la mère en paramètre
        }
    }
    
    ArbreAfficherAscendantsRecursif(descendant, 0);
    printf("\n");
}

void ArbreEcrireAscendantsGV(tArbre Arbre, int Identifiant, char Fichier[]) {
    FILE *f;
    f = fopen(Fichier,"wt");

    fputs("digraph {\n\trankdir=\"BT\";\n\n",f); //ligne 1, 2 et 3
    fputs("\tnode [shape=box,fontname=\"Arial\",fontsize=10];\n",f); //ligne 4 et 5

    fputs("\n\tedge [dir=none];\n",f); //ligne 6

    struct sFiche *personne = Arbre->pPremiere;
    struct sFiche *descendant = NULL;
    tIdentite id = NULL;

    while (personne != NULL) { //recherche la personne dont le champ Identifiant de la structure Identite correspond
        id = personne->Identite;
        if (IdentiteIdentifiant(id) == Identifiant)  
            descendant = personne;
        personne = personne->pSuivante;
    }


    id = descendant->Identite;
    if (IdentiteSexe(id) == 'M')
        fputs("\n\tnode [color=blue];\n",f);
    else if (IdentiteSexe(id) == 'F')
        fputs("\n\tnode [color=green];\n",f);
    
    fprintf(f,"\t%d [label=\"%s\\n%s\\n%s\"];\n", IdentiteIdentifiant(id), IdentiteNom(id), IdentitePrenom(id), IdentiteDateNaissance(id));
    

    void ArbreEcrireAscendantsGVRecursif(struct sFiche *Descendant) { //fonction récursive locale écrivant les noeuds et liens de parenté des ascendants de la personne passée en paramètre
        struct sFiche *AscendantP = Descendant->pPere;
        struct sFiche *AscendantM = Descendant->pMere;
        tIdentite id_d = Descendant->Identite;
        tIdentite id_p;
        tIdentite id_m;
        

        if (AscendantP != NULL) { //si le père est connu
            id_p = AscendantP->Identite;
            fputs("\n\tnode [color=blue];\n",f);
            fprintf(f,"\t%d [label=\"%s\\n%s\\n%s\"];\n", IdentiteIdentifiant(id_p), IdentiteNom(id_p), IdentitePrenom(id_p), IdentiteDateNaissance(id_p));
            fprintf(f,"\t%d -> %d;\n", IdentiteIdentifiant(id_d), IdentiteIdentifiant(id_p));
            ArbreEcrireAscendantsGVRecursif(AscendantP); //appelle la fonction avec le père en paramètre
        }

        if (AscendantM != NULL) { //si la mère est connue
            id_m = AscendantM->Identite;
            fputs("\n\tnode [color=green];\n",f);
            fprintf(f,"\t%d [label=\"%s\\n%s\\n%s\"];\n", IdentiteIdentifiant(id_m), IdentiteNom(id_m), IdentitePrenom(id_m), IdentiteDateNaissance(id_m));
            fprintf(f,"\t%d -> %d;\n", IdentiteIdentifiant(id_d), IdentiteIdentifiant(id_m));
            ArbreEcrireAscendantsGVRecursif(AscendantM); //appelle la fonction avec la mère en paramètre
        }
    }

    ArbreEcrireAscendantsGVRecursif(descendant);

    fputc('}',f); //dernière ligne
    
    fclose(f);
}