#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "liste.h"
#include "stats.h"
#include "tests.h"
#include <stdbool.h>



int main(int argc, char **argv){
   if (argc != 2) {
      printf("Usage: %s <filename>\n", argv[0]);
      return 1;
    }

   // permet de definir si le joueur veut des statistques
   bool stat_mode = false;
   Statistiques stats;
   int nbr_ligne_fichier;

   if (argc == 3 && strcmp(argv[1], "-S")== 0){
      printf("Le mode statistique est active un fichier nome %s sera genere\n", argv[2]);
      stat_mode = true;
      initialiser_statistiques(&stats);
   }else if(argc >= 2) {
      printf("Usage : <%s> -S <nom_du_fichier>",argv[0]);
      exit(-1);
   }

   Liste_categorie *liste_categorie = malloc(sizeof(Liste_categorie));
   initialiser_liste_categorie(liste_categorie);

   lire_categories_et_recettes(liste_categorie, argv[1],&nbr_ligne_fichier);
   trier_liste_categorie(liste_categorie);
   

    // Demander à l'utilisateur de saisir une instruction
    // Si seul le nom de la catégorie est fourni, effectuer une recherche par catégorie
    char entree_utilisateur[100]; // Supposons que la longueur maximale de l'entrée utilisateur est de 100 caractères

    printf("Veuillez saisir votre recherche (categorie ou categorie + mot-cle) : ");
    scanf("%[^\n]", entree_utilisateur);

    // Convertir l'entrée utilisateur en minuscules pour faciliter la comparaison
   for (int i = 0; entree_utilisateur[i]; i++) {
       entree_utilisateur[i] = tolower(entree_utilisateur[i]);
   }

   char *nom_categorie = strtok(entree_utilisateur, " ");
   char *mot_cle = strtok(NULL, " ");

   if (nom_categorie != NULL && strtok(NULL, " ") == NULL) {
       if (mot_cle == NULL) {
          rechercher_par_categorie(liste_categorie, nom_categorie);
       } else {
          rechercher_par_categorie_mot_cle(liste_categorie, nom_categorie, mot_cle);
       }
    } else {
       printf("Instruction invalide. Veuillez saisir une instruction valide.\n");
    }

   if(stat_mode){
      mettre_ajour_statistiques(&stats,nbr_ligne_fichier);
      ecrire_statistiques_fichier(argv[2],&stats);   
   }

    // Liberer la memoire
   liberer_liste_categorie(liste_categorie);
   free(liste_categorie);


   return 0;
}
