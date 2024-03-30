#include "liste.h"
#include<stdio.h>
#include<stdlib.h>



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
