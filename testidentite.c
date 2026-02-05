#include <stdio.h>
#include <stdlib.h>
#include "identite.h"

int main(void) {
    int Identifiant = 16;
    char Nom[] = "DUFF", Prenom[] = "John", Sexe = 'M', DateNais[] = "13/12/2001";
    tIdentite id_test1 = IdentiteCreer(Identifiant, Nom, Prenom, Sexe, DateNais);
    
    printf("Création d'une identité : \n");
    IdentiteAfficher(id_test1);
    printf("\n \n");
    
    FILE *f;
    f = fopen("personne.ind","rt");
    tIdentite id_test2 = IdentiteLiref(f);
    fclose(f);
    
    printf("Lecture d'une identité : \n");
    IdentiteAfficher(id_test2);
    printf("\n \n");

    IdentiteLiberer(id_test1);
    IdentiteLiberer(id_test2);

    return 0;
}