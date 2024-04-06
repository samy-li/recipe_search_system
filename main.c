#include <stdio.h>
#include <stdlib.h>
#include "liste.h"
#include "stats.h"
#include "tests.h"


int main(int argc, char **argv){
   if (argc != 2) {
      printf("Usage: %s <filename>\n", argv[0]);
      return 1;
    }


   Liste_categorie *liste_categorie = malloc(sizeof(Liste_categorie));
   initialiser_liste_categorie(liste_categorie);

   lire_categories_et_recettes(liste_categorie, argv[1]);
   trier_liste_categorie(liste_categorie);
   afficher_structure_donnees(liste_categorie);


   return 0;
}
