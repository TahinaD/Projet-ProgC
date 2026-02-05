#include <stdio.h>
#include <stdlib.h>
#include "identite.h"

# define LG_DATE 10 // Nombre de caractères d’une date sous la forme jj / mm / aaaa

struct sIdentite {
    int Identifiant ; // Identifiant unique
    char * Nom ; // Nom (chaîne de caractères allouée dynamiquement)
    char * Prenom ; // Prénom (chaîne de caractères allouée dynamiquement)
    char Sexe ; // ’F’ ou ’M’
    char DateNaissance [LG_DATE +1]; // Date de naissance sous la forme jj / mm / aaaa
};

tIdentite IdentiteCreer(int Id, char *Nom, char *Prenom, char Sexe, char DateNais[]) {
    tIdentite id = malloc(sizeof(struct sIdentite)); //alloue une structure Identitée
    if (id == NULL) //retourne NULL s'il y a un problème d'allocation mémoire
        return NULL;

    (*id).Identifiant = Id; //affecte Id au champ Identifiant de la structure Identite

    int nbN = 0;
    while (Nom[nbN] != '\0') { //compte le nombre de caractères dans Nom
        nbN++;
    }
    nbN++;
    char *N = NULL;
    N = malloc(nbN*sizeof(char)); //alloue une chaine de charactère N
    if (N == NULL) //retourne NULL s'il y a un problème d'allocation mémoire
        return NULL;

    for (int i = 0; i<nbN; i++) { //copie la chaine de caractères
        N[i] = Nom[i];
    }
    (*id).Nom = N; //affecte N au champ Nom de la structure Identite

    int nbP = 0;
    while (Prenom[nbP] != '\0') { //compte le nombre de caractères dans Prenom
        nbP++;
    }
    nbP++;
    char *P = NULL;
    P = malloc(nbP*sizeof(char)); //alloue une chaine de charactère P
    if (P == NULL) //retourne NULL s'il y a un problème d'allocation mémoire
        return NULL;

    for (int i = 0; i<nbP; i++) { //alloue une chaine de caractères
        P[i] = Prenom[i];
    }
    (*id).Prenom = P; //affecte P au champ Prenom de la structure Identite

    (*id).Sexe = Sexe; //affecte Sexe au champ Sexe de la structure Identite
    for (int i = 0; i<LG_DATE +1; i++)
        (*id).DateNaissance[i] = DateNais[i]; //affecte DateNais au champ DateNaissance de la structure Identite
    return id;
}

int IdentiteIdentifiant(tIdentite Identite) {
    return (*Identite).Identifiant;
}

char *IdentiteNom(tIdentite Identite) {
    return Identite->Nom;
}

char *IdentitePrenom(tIdentite Identite) {
    return Identite->Prenom;
}

char IdentiteSexe(tIdentite Identite) {
    return (*Identite).Sexe;
}

char *IdentiteDateNaissance(tIdentite Identite) {
    return (*Identite).DateNaissance;
}

void IdentiteAfficher(tIdentite Identite) {
    int ID = IdentiteIdentifiant(Identite);
    char *N = IdentiteNom(Identite);
    char *P = IdentitePrenom(Identite);
    char S = IdentiteSexe(Identite);
    char *DN = IdentiteDateNaissance(Identite);
    printf("[%d] %s %s, %c, %s", ID, N, P, S, DN);
}

void IdentiteLiberer(tIdentite Identite) {
    free(Identite->Nom);
    free(Identite->Prenom);
    free(Identite);
}

tIdentite IdentiteLiref(FILE *f) {
    if (f == NULL) //retourne NULL si le fichier est vide
        return NULL;

    long position = ftell(f); //sauvegarde la position actuelle
    
    char ch[81];
    fgets(ch, 81, f); //lit la prochaine ligne
    if ((ch[0] == '\n') || (ch[0] == EOF)) //retourne NULL si la ligne est vide ou la fin du fichier est atteinte
        return NULL;
    else //retourne à la position mémorisée sinon
        fseek(f, position, SEEK_SET);
    
    int ID;
    fscanf(f,"%d", &ID); //affecte la valeur lue dans ID
    
    fgetc(f); //passe le '\n' pour aller vers la prochaine ligne
    position = ftell(f); //sauvegarde la position actuelle
    fgets(ch, 81, f); //lit la prochaine ligne 
    if ((ch[0] == '\n') || (ch[0] == EOF))
        return NULL;
    else
        fseek(f, position, SEEK_SET);
    
    char Nom[81];
    fscanf(f,"%s", Nom);
    
    fgetc(f);
    position = ftell(f);
    fgets(ch, 81, f);
    if ((ch[0] == '\n') || (ch[0] == EOF))
        return NULL;
    else
        fseek(f, position, SEEK_SET);

    char Prenom[81];
    fscanf(f,"%s", Prenom);
    
    fgetc(f);
    position = ftell(f);
    fgets(ch, 81, f);
    if ((ch[0] == '\n') || (ch[0] == EOF))
        return NULL;
    else
        fseek(f, position, SEEK_SET);

    char Sexe;
    fscanf(f,"%c", &Sexe);
    
    fgetc(f);
    position = ftell(f);
    fgets(ch, 81, f);
    if ((ch[0] == '\n') || (ch[0] == EOF))
        return NULL;
    else
        fseek(f, position, SEEK_SET);

    char DateNais[11];
    fscanf(f,"%s", DateNais);
    
    fgetc(f);
    
    tIdentite id;
    id = IdentiteCreer(ID, Nom, Prenom, Sexe, DateNais);
    
    return id;
}