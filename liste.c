#include "liste.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>



void initialisation_liste_categorie(Liste_categorie *liste) {
    liste->size = 0;
    liste->categorie_head = NULL;
}


void liberer_liste_categorie(Liste_categorie *liste) {
    if (liste == NULL)
        return;

    struct Categorie *current_cat = liste->categorie_head;
    struct Categorie *next_cat;

    while (current_cat != NULL) {
        next_cat = current_cat->categorie_suivante;
        free(current_cat->nom_categorie);
        free(current_cat);
        current_cat = next_cat;
    }

    liste->categorie_head = NULL;
    liste->size = 0;
}


void ajouter_categorie(Liste_categorie *liste_cat, char *nom_cat) {
   struct Categorie *cat = malloc(sizeof(struct Categorie));
   if (cat == NULL) {
      fprintf(stderr, "Erreur lors de l'initialisation d'une categorie\n");
      exit(-1);
    }
   cat->nom_categorie = malloc(strlen(nom_cat) + 1);
   if (cat->nom_categorie == NULL) {
        fprintf(stderr, "Erreur lors de l'initialisation du nom d'une categorie\n");
        exit(-1);
    }
    strcpy(cat->nom_categorie, nom_cat);

    // Vérifier si la categorie existe deja dans la liste
    struct Categorie *current_cat = liste_cat->categorie_head;
   while (current_cat != NULL) {
      if (strcmp(current_cat->nom_categorie, nom_cat) == 0) {
            // printf("Categorie deja existante\n");
            free(cat->nom_categorie);
            free(cat);
            return;
        }
        current_cat = current_cat->categorie_suivante;
    }

    // Si la categorie n'existe pas encore, l'ajouter à la liste
    cat->categorie_suivante = liste_cat->categorie_head;
    cat->liste_recette = NULL; // Initialisation de la liste de recettes à NULL
    liste_cat->categorie_head = cat;
    liste_cat->size++;
}
