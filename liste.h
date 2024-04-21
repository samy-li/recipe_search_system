#ifndef LISTE_H
#define LISTE_H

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


//pour le tri des categories et recettes j'ai choisi d'utiliser l'algorithme merge & sort


/**
 * Fusionne deux sous-tableaux triés en un seul tableau trié.
 * Fonction inspiré de ces sources:
 * https://www.geeksforgeeks.org/merge-sort-for-linked-list/
 * https://www.prepbytes.com/blog/linked-list/merge-sort-on-a-singly-linked-list/
 * 
 * @param categories[] Un tableau de pointeurs vers les catégories.
 * @param gauche Indice du début du premier sous-tableau.
 * @param milieu Indice de la fin du premier sous-tableau et du début du second sous-tableau.
 * @param droite Indice de la fin du second sous-tableau.
 */
void merge(struct Categorie *categories[], int gauche, int milieu, int droite);


/**
 * Trie un tableau de pointeurs vers des categories en utilisant l'algorithme de tri fusion (merge sort).
 * Fonction inspiré de ces sources:
 * https://www.geeksforgeeks.org/merge-sort-for-linked-list/
 * https://www.prepbytes.com/blog/linked-list/merge-sort-on-a-singly-linked-list/
 * https://www.prepbytes.com/blog/linked-list/c-program-for-merge-sort-for-linked-lists/
 *
 * @param categories[] Un tableau de pointeurs vers les catégories.
 * @param debut Indice du début du tableau.
 * @param fin Indice de la fin du tableau.
 */
void mergeSort(struct Categorie *categories[], int debut, int fin);



/**
 * Lit les categories et les recettes a partir d'un fichier et les stocke dans une liste de categories.
 * 
 * @param liste Un pointeur vers la liste de categories.
 * @param nom_fichier Le nom du fichier contenant les categories et les recettes.
 * @param nbr_ligne_fichier Un pointeur vers une variable pour stocker le nombre de lignes dans le fichier.
 */
void lire_categories_et_recettes(Liste_categorie *liste, const char *nom_fichier, int *nbr_ligne_fichier);


/**
 * Ajoute une nouvelle categorie a une liste de categories.
 *
 * Cette fonction cree une nouvelle categorie avec le nom specifie et l'ajoute a la liste
 * de categories passee en parametre. Si une categorie avec le meme nom existe deja dans la liste, la
 * fonction ne fait rien.
 *
 * @param liste_cat Un pointeur vers la liste de categories a laquelle ajouter la nouvelle categorie.
 * @param nom_cat Le nom de la nouvelle catégorie a ajouter.
 */
void ajouter_categorie(Liste_categorie *liste_cat, char *nom_cat);



/**
 * Ajoute une recette à une categorie dans une liste de categories.
 * 
 * Cette fonction ajoute le nom de la recette specifiee à la categorie ayant le nom
 * donne dans la liste de categories. Si la categorie n'existe pas, elle sera creee.
 * 
 * @param liste Pointeur vers la liste de categories.
 * @param nom_categorie Le nom de la categorie à laquelle la recette sera ajoutee.
 * @param nom_recette Le nom de la recette à ajouter.
 */
void ajouter_recette_a_categorie(Liste_categorie *liste, char *nom_categorie, char *nom_recette);


/**
 * Affiche le contenu de la liste de catgories.
 * 
 * Cette fonction affiche le contenu de la liste de categories
 * 
 * @param liste Pointeur vers la liste de categories a afficher.
 */
void afficher_contenu_liste(Liste_categorie *liste);


/**
 * Trie la liste de categories par ordre alphabetique.
 * 
 * Cette fonction trie la liste de categories par ordre alphabetique en fonction
 * des noms des categories.
 * 
 * @param liste Pointeur vers la liste de categories a trier.
 */
void trier_liste_categorie(Liste_categorie *liste);


/**
 * Fusionne deux sous-tableaux triés de pointeurs vers des recettes en un seul tableau trié.
 *
 * Fonction inspiré de ces sources:
 * https://www.geeksforgeeks.org/merge-sort-for-linked-list/
 * https://www.prepbytes.com/blog/linked-list/merge-sort-on-a-singly-linked-list/
 * https://www.prepbytes.com/blog/linked-list/c-program-for-merge-sort-for-linked-lists/
 * 
 * @param recettes Un tableau de pointeurs vers les recettes.
 * @param debut Indice du début du premier sous-tableau.
 * @param milieu Indice de la fin du premier sous-tableau et du début du second sous-tableau.
 * @param fin Indice de la fin du second sous-tableau.
 */
void merge_recettes(struct Recette **recettes, int debut, int milieu, int fin);


/**
 * Trie un tableau de pointeurs vers des recettes en utilisant l'algorithme de tri fusion (merge sort).
 * 
 * Fonction inspiré de ces sources:
 * https://www.geeksforgeeks.org/merge-sort-for-linked-list/
 * https://www.prepbytes.com/blog/linked-list/merge-sort-on-a-singly-linked-list/
 * https://www.prepbytes.com/blog/linked-list/c-program-for-merge-sort-for-linked-lists/ 
 * @param recettes Un tableau de pointeurs vers les recettes.
 * @param debut Indice du début du tableau.
 * @param fin Indice de la fin du tableau.
 */
void mergeSort_recettes(struct Recette ** recettes, int debut, int fin);


/**
 * Affiche la structure de données contenant les catégories et les recettes.
 * 
 * @param liste Un pointeur vers la liste de catégories.
 */
void afficher_structure_donnees(Liste_categorie *liste);


/**
 * Recherche des recettes par categorie.
 * 
 * Cette fonction recherche et affiche toutes les recettes appartenant a la categorie
 * spécifiée dans la liste de catégories.
 * 
 * @param liste Pointeur vers la liste de categories dans laquelle effectuer la recherche.
 * @param categorie_recherchee Le nom de la catégorie a rechercher.
 */
void rechercher_par_categorie(Liste_categorie *liste,char *categorie_recherchee);


/**
 * Recherche des recettes par categorie et mot-cle.
 * 
 * Cette fonction recherche et affiche toutes les recettes appartenant a la categorie
 * specifiee qui contiennent le mot-cle specifie dans la liste de categories.
 * 
 * @param liste_categorie Pointeur vers la liste de categories dans laquelle effectuer la recherche.
 * @param nom_categorie Le nom de la categorie dans laquelle effectuer la recherche.
 * @param mot_cle Le mot-cle a rechercher dans les recettes de la categorie speifiee.
 */
void rechercher_par_categorie_mot_cle(Liste_categorie *liste_categorie,char *nom_categorie,char  *mot_cle);

#endif
