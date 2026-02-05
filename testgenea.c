#include <stdio.h>
#include <stdlib.h>
#include "genea.h"
#include "identite.h"

int main(int argc, char *argv[]) {
    if (argc == 3) {
        tArbre Arbre = ArbreLirePersonnesFichier(argv[1]);

        ArbreLireLienParenteFichier(Arbre, argv[2]);

        ArbreAfficher(Arbre);

        ArbreLiberer(Arbre);
    }

    return 0;
}