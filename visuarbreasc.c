#include <stdio.h>
#include <stdlib.h>
#include "genea.h"
#include "identite.h"

int main(int argc, char *argv[argc]) {
    if (argc == 5) {
        tArbre Arbre = ArbreLirePersonnesFichier(argv[1]);

        ArbreLireLienParenteFichier(Arbre, argv[2]);

        int Identifiant_Descendant = *argv[3] - '0';
        
        ArbreAfficherAscendants(Arbre, Identifiant_Descendant);

        ArbreEcrireAscendantsGV(Arbre, Identifiant_Descendant, argv[4]);

        ArbreLiberer(Arbre);
    }
    
    return 0;
}