#include "stats.h"
#include <stdio.h>





void mettre_a_jour_statistiques(Statistiques *stats, int nbr_ligne_fichier){
   stats->nbr_ligne_fichier = nbr_ligne_fichier;


}

void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats){
   FILE *file = fopen(nom_fichier,"w");
   if(file !=NULL){
      fprintf(file,"Le nombre de ligne du fichier d'entrée est : %d\n", stats->nbr_ligne_fichier);

   }

}
