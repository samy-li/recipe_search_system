#ifndef STATS_H
#define STATS_H
#include "liste.h"
typedef struct {
   int nbr_ligne_fichier;
   int nbr_mot_sans_dbln;
   int nbr_mot_avec_dbln;
   char lettre_plus_freq;
   int nbr_categories;
   int nbr_recettes;
   char *cat_avec_plus_recettes;
   char *recette_plus_longue;

} Statistiques;

/**
 * Initialise la structure de statistiques avec des valeurs par défaut.
 * @param stats Un pointeur vers une structure Statistiques à initialiser.
 */
void initialiser_statistiques(Statistiques *stats);


void mettre_ajour_statistiques(Statistiques *stats, int nbr_lignes_fichier, int nbr_categories, int nbr_recettes, char *cat_avec_plus_recette, char *recette_la_plus_longue);


/**
 * Ecrit les statistiques dans un fichier specifie.
 * @param nom_fichier Le nom du fichier ou écrire les statistiques.
 * @param stats Un pointeur vers une structure Statistiques a ecrire dans le fichier.
 */
void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats);


/**
 * Calcule le nombre total de categories dans la liste.
 * 
 * @param l - La liste de catégories à analyser.
 * @return Le nombre total de catégories dans la liste.
 */
int calcul_nbr_categories(Liste_categorie l);


/**
 * Trouve la categorie avec le plus grand nombre de recettes de la liste de categories.
 * 
 * @param liste - La liste de catégories à analyser.
 * @return Le nom de la catégorie avec le plus grand nombre de recettes.
 */
char *cat_avec_plus_grand_nbr_recette(Liste_categorie liste);


/**
 * Trouve la recette la plus longue (en termes de nombre de caracteres).
 * 
 * @param liste - La liste de categories a analyser.
 * @return Le nom de la recette la plus longue.
 */
char *recette_la_plus_longue(Liste_categorie liste);


/**
 * Calcule le nombre total de recettes.
 * 
 * @param nom_fichier - Le nom du fichier contenant les recettes.
 * @return Le nombre total de recettes dans le fichier.
 */
int nbr_recette(char *nom_fichier);


#endif
