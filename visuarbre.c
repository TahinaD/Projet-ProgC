#include <stdio.h>
#include <stdlib.h>
#include "genea.h"
#include "identite.h"

int main(int argc, char *argv[argc]) {
    if (argc == 4) {
        tArbre Arbre = ArbreLirePersonnesFichier(argv[1]);

        ArbreLireLienParenteFichier(Arbre, argv[2]);

        ArbreEcrireGV(Arbre, argv[3]);

        ArbreLiberer(Arbre);
    }
    
    return 0;
}