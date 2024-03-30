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


void initialiser_liste_categorie(Liste_categorie *liste);

void free_liste_categorie(Liste_categorie *liste);

#endif
