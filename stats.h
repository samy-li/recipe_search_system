#ifndef STATS_H
#define STATS_H

typedef struct {
   int nbr_ligne_fichier;
   int nbr_mot_sans_dbln;
   int nbr_mot_avec_dbln;
   int lettre_plus_freq;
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


void mettre_ajour_statistiques(Statistiques *stats, int nbr_lignes_fichier);


#endif
