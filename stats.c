#include "stats.h"
#include <stdio.h>
#include <string.h>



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

void mettre_ajour_statistiques(Statistiques *stats, int nbr_ligne_fichier, int nbr_categories, int nbr_recettes, char *cat_avec_plus_recette,char *recette_la_plus_longue){
   stats->nbr_ligne_fichier = nbr_ligne_fichier;
   stats->nbr_categories = nbr_categories;
   stats->nbr_recettes = nbr_recettes;
   stats->cat_avec_plus_recettes = cat_avec_plus_recette;
   stats->recette_plus_longue = recette_la_plus_longue;


}

void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats){
   FILE *file = fopen(nom_fichier,"w");
   if(file !=NULL){
      fprintf(file,"Le nombre de lignes du fichier d'entrée est : %d\n", stats->nbr_ligne_fichier);
      fprintf(file,"Le nombre de catégories est : %d\n", stats->nbr_categories);
      fprintf(file,"Le nombre de recettes est : %d\n", stats->nbr_recettes);
      fprintf(file,"La catégorie avec le plus grand nombre de recettes est : %s\n", stats->cat_avec_plus_recettes);
      fprintf(file,"La recetteavec le plus longue est : %s\n", stats->recette_plus_longue);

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

char *cat_avec_plus_grand_nbr_recette(Liste_categorie liste){
   int nbr_max;
   int nbr_rec;
   char *categorie;
   struct Categorie *cat = liste.categorie_head;
   while(cat->categorie_suivante != NULL){
      nbr_rec = 0;
      struct Recette *recette = cat->liste_recette;
      if(recette != NULL){
         while(recette->recette_suivante !=NULL){
            nbr_rec++;
            recette = recette->recette_suivante;
         }
      
      if(nbr_rec > nbr_max){
         nbr_max = nbr_rec;
         categorie = cat->nom_categorie;
      }

      cat = cat->categorie_suivante;
      }}
      return categorie;

}


char *recette_la_plus_longue(Liste_categorie liste){
   char *recette;
   int recette_len;
   int taille_max;
   while(liste.categorie_head != NULL){
      while(liste.categorie_head->liste_recette != NULL){
         recette_len = strlen(liste.categorie_head->liste_recette->nom_recette);

         if(recette_len>taille_max){
            taille_max = recette_len;
            recette = liste.categorie_head->liste_recette->nom_recette;
         }
         liste.categorie_head->liste_recette = liste.categorie_head->liste_recette->recette_suivante;
      }
      liste.categorie_head = liste.categorie_head->categorie_suivante;

   }
   return recette;
}

int nbr_recette(Liste_categorie liste){
   int nbr = 0;
   struct Categorie *cat = liste.categorie_head;
   while(cat != NULL){
      struct Recette *recette = cat->liste_recette;
      while(recette != NULL){
         printf("%s\n", recette->nom_recette);
         nbr++;
         recette = recette->recette_suivante;
      }
      cat = cat->categorie_suivante;
   
   }
   return nbr;
   

}


