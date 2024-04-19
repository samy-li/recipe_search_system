#include "stats.h"
#include <stdio.h>



void initialiser_statistiques(Statistiques *stats){
   stats->nbr_ligne_fichier = 0;
   stats->nbr_mot_sans_dbln = 0;
   stats->nbr_mot_avec_dbln = 0;
   stats->lettre_plus_freq = '?';
   stats->nbr_categories = 0;
   stats->nbr_recettes = 0;
   stats->cat_avec_plus_recettes = "?";
   stats->recette_plus_longue = "?";
}

void mettre_ajour_statistiques(Statistiques *stats, int nbr_ligne_fichier, int nbr_categories, int nbr_recettes){
   stats->nbr_ligne_fichier = nbr_ligne_fichier;
   stats->nbr_categories = nbr_categories;
   stats->nbr_recettes = nbr_recettes;


}

void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats){
   FILE *file = fopen(nom_fichier,"w");
   if(file !=NULL){
      fprintf(file,"Le nombre de lignes du fichier d'entrée est : %d\n", stats->nbr_ligne_fichier);
      fprintf(file,"Le nombre de catégories est : %d\n", stats->nbr_categories);
      fprintf(file,"Le nombre de recettes est : %d\n", stats->nbr_recettes);

   }

}

int calcul_nbr_categories(Liste_categorie liste){
   int nbr_categories = 0; 
   while(liste.categorie_head != NULL){
      nbr_categories++;
      liste.categorie_head = liste.categorie_head->categorie_suivante;
   }
   return nbr_categories;

}
