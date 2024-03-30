#ifndef LISTE_H
#define LISTE_h

// recette
struct Recette {
    char *nom_recette;
    struct Recette *recette_suivante;
};

typedef struct {
    struct Recette *recette_head;
    int size;
} Liste_recette;

// categorie
struct Categorie {
    char *nom_categorie;
    struct Categorie *categorie_suivante;
    struct Recette *liste_recette;
};

typedef struct {
    struct Categorie *categorie_head;
    int size;
} Liste_categorie;

/**
 * Initialise la liste cahainee de categories.
 * 
 * Cette fonction initialise les champs appropries d'une liste chainee de categories.
 * 
 * @param liste Un pointeur vers la liste de categories a initialiser.
 */
void initialiser_liste_categorie(Liste_categorie *liste);


/**
 * Libere la memoire allouee pour une liste chainee de categories.
 *
 * Cette fonction libère la memoire allouee pour une liste de categories, y compris
 * celle allouee pour chaque element de la liste.
 *
 * @param liste Un pointeur vers la liste de categories à liberer.
 */
void liberer_liste_categorie(Liste_categorie *liste);


void ajouter_categorie(Liste_categorie *liste_cat, char *nom_cat);

#endif
