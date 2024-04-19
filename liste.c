#include "liste.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "stats.h"



void initialiser_liste_categorie(Liste_categorie *liste) {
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

void lire_categories_et_recettes(Liste_categorie *liste, const char *nom_fichier, int *nbr_ligne_fichier, int *nbr_recettes) {
   FILE *fichier = fopen(nom_fichier, "r");
   if (fichier == NULL) {
      fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nom_fichier);
      exit(EXIT_FAILURE);
   }

   char buffer[120];

   while (fgets(buffer, sizeof(buffer), fichier) != NULL) {
      char *token = strtok(buffer, "[]");
      (*nbr_ligne_fichier)++;
      // vu qu'on divise la ligne en tokens delimite par le  caractere "[" ou "]"
      // donc forcement le token qui commence juste apres "[" et se termine juste avant "]" correspond a une categorie
      int inside_brackets = 0; // Permet de verifier si nous somme a l'interieur des crochets
      char *nom_categorie = NULL;
      char *recette = token;

      while (token != NULL) {
         if (inside_brackets) {
            nom_categorie = token;
            ajouter_categorie(liste, nom_categorie);
            ajouter_recette_a_categorie(liste, nom_categorie, recette);
         }else{
            (*nbr_recettes)++;
         }

         inside_brackets = !inside_brackets; // Inverser et remettre a 0 lorsqu'on sort des crochets
         token = strtok(NULL, "[]");
      }
   }
   fclose(fichier);
}


void merge(struct Categorie * categories[], int gauche, int milieu, int droite) {
   int taille_gauche = milieu - gauche + 1;
   int taille_droite = droite - milieu;

   struct Categorie * gauche_categories[taille_gauche], * droite_categories[taille_droite];

   for (int i = 0; i < taille_gauche; i++)
      gauche_categories[i] = categories[gauche + i];
   for (int j = 0; j < taille_droite; j++)
      droite_categories[j] = categories[milieu + 1 + j];

   int indice_gauche = 0, indice_droite = 0, indice_courant = gauche;

   while (indice_gauche < taille_gauche && indice_droite < taille_droite) {
      if (strcmp(gauche_categories[indice_gauche] -> nom_categorie, droite_categories[indice_droite] -> nom_categorie) <= 0) {
         categories[indice_courant] = gauche_categories[indice_gauche];
         indice_gauche++;
      } else {
         categories[indice_courant] = droite_categories[indice_droite];
         indice_droite++;
      }
      indice_courant++;
   }

   while (indice_gauche < taille_gauche) {
      categories[indice_courant] = gauche_categories[indice_gauche];
      indice_gauche++;
      indice_courant++;
   }

   while (indice_droite < taille_droite) {
      categories[indice_courant] = droite_categories[indice_droite];
      indice_droite++;
      indice_courant++;
   }
}

void mergeSort(struct Categorie * categories[], int debut, int fin) {
   if (debut < fin) {
      int milieu = debut + (fin - debut) / 2;

      mergeSort(categories, debut, milieu);
      mergeSort(categories, milieu + 1, fin);

      merge(categories, debut, milieu, fin);
   }
}

void ajouter_recette_a_categorie(Liste_categorie * liste, char *nom_categorie, char * nom_recette) {
      // Recherche de la categorie correspondante dans la liste
    struct Categorie * categorie = liste -> categorie_head;
    while (categorie != NULL) {
       if (strcmp(categorie -> nom_categorie, nom_categorie) == 0) {
        // Une fois trouvee, ajoute le nom de la recette a cette categorie
       struct Recette * recette = malloc(sizeof(struct Recette));
       if (recette == NULL) {
         fprintf(stderr, "Erreur lors de l'allocation de memoire pour une recette\n");
         exit(-1);
       }
       recette -> nom_recette = malloc(strlen(nom_recette) + 1);
      if (recette -> nom_recette == NULL) {
         fprintf(stderr, "Erreur lors de l'allocation de memoire pour le nom  d'une recette\n");
         exit(-1);
      }
      strcpy(recette -> nom_recette, nom_recette);
      recette -> recette_suivante = NULL;

      // Ajoute la recette à la categorie
      if (categorie -> liste_recette == NULL) {
         categorie -> liste_recette = recette; // Si la liste de recettes est vide
      } else {
           // Sinon, parcourt la liste jusqu'à la dernière recette
      struct Recette * derniere_recette = categorie -> liste_recette;
      while (derniere_recette -> recette_suivante != NULL) {
         derniere_recette = derniere_recette -> recette_suivante;
        }
        // Ajoute la nouvelle recette à la fin de la liste
        derniere_recette -> recette_suivante = recette;
        }
      // Trie la liste des recettes de la catégorie en ordre alphabétique
   struct Recette * recettes_array[liste -> size];
   int i = 0;
   struct Recette * current_recette = categorie -> liste_recette;
   while (current_recette != NULL) {
      recettes_array[i++] = current_recette;
      current_recette = current_recette -> recette_suivante;
   }
   mergeSort_recettes(recettes_array, 0, i - 1);
   categorie -> liste_recette = recettes_array[0];
   for (int j = 0; j < i - 1; j++) {
      recettes_array[j] -> recette_suivante = recettes_array[j + 1];
   }
   recettes_array[i - 1] -> recette_suivante = NULL;

   return; // Sort de la fonction après avoir ajouté la recette
   }
   categorie = categorie -> categorie_suivante; // Passe à la catégorie suivante
   }
   // Si la catégorie n'est pas trouvée, affiche un message d'erreur
   fprintf(stderr, "Erreur : Categorie non trouvée\n");
}

void afficher_structure_donnees(Liste_categorie * liste) {
   struct Categorie * categorie = liste -> categorie_head;
   while (categorie != NULL) {
      printf("Categorie : %s\n", categorie -> nom_categorie);
      printf("Recettes :\n");
      struct Recette * recette = categorie -> liste_recette;
      while (recette != NULL) {
         printf("- %s\n", recette -> nom_recette);
         recette = recette -> recette_suivante;
      }
      categorie = categorie -> categorie_suivante;
   }

   fprintf(stderr, "Erreur : Categorie non trouvée\n");
   
}

void trier_liste_categorie(Liste_categorie * liste) {
   if (liste == NULL || liste -> size <= 1)
      return;

   struct Categorie * arr[liste -> size];
   int i = 0;

   struct Categorie * current_cat = liste -> categorie_head;
   while (current_cat != NULL) {
      arr[i++] = current_cat;
      current_cat = current_cat -> categorie_suivante;
   }

   mergeSort(arr, 0, liste -> size - 1);

   liste -> categorie_head = arr[0];
   for (int j = 0; j < liste -> size - 1; j++)
      arr[j] -> categorie_suivante = arr[j + 1];
   arr[liste -> size - 1] -> categorie_suivante = NULL;
}

void merge_recettes(struct Recette ** recettes, int debut, int milieu, int fin) {
   int taille_gauche = milieu - debut + 1;
   int taille_droite = fin - milieu;

   struct Recette * gauche_recettes[taille_gauche], * droite_recettes[taille_droite];

   for (int i = 0; i < taille_gauche; i++)
      gauche_recettes[i] = recettes[debut + i];
   for (int j = 0; j < taille_droite; j++)
      droite_recettes[j] = recettes[milieu + 1 + j];

   int indice_gauche = 0, indice_droite = 0, indice_courant = debut;

   while (indice_gauche < taille_gauche && indice_droite < taille_droite) {
      if (strcmp(gauche_recettes[indice_gauche] -> nom_recette, droite_recettes[indice_droite] -> nom_recette) <= 0) {
         recettes[indice_courant] = gauche_recettes[indice_gauche];
         indice_gauche++;
      } else {
         recettes[indice_courant] = droite_recettes[indice_droite];
         indice_droite++;
      }
      indice_courant++;
   }

   while (indice_gauche < taille_gauche) {
      recettes[indice_courant] = gauche_recettes[indice_gauche];
      indice_gauche++;
      indice_courant++;
   }

   while (indice_droite < taille_droite) {
      recettes[indice_courant] = droite_recettes[indice_droite];
      indice_droite++;
      indice_courant++;
   }
}


void mergeSort_recettes(struct Recette ** recettes, int debut, int fin) {
   if (debut < fin) {
      int milieu = debut + (fin - debut) / 2;

      mergeSort_recettes(recettes, debut, milieu);
      mergeSort_recettes(recettes, milieu + 1, fin);

      merge_recettes(recettes, debut, milieu, fin);
   }
}

void rechercher_par_categorie(Liste_categorie * liste, char * categorie_recherchee) {

   // Parcourir la liste des categories pour trouver la categorie correspondante
   struct Categorie * categorie = liste -> categorie_head;
   while (categorie != NULL) {
      char categorie_actuelle[100];
      strcpy(categorie_actuelle, categorie -> nom_categorie);

      // Convertir le nom de la categorie actuelle en minuscules pour la comparaison insensible à la casse
      for (int i = 0; categorie_actuelle[i]; i++) {
         categorie_actuelle[i] = tolower(categorie_actuelle[i]);
      }

      // Si la categorie correspond à celle recherchee, afficher les recettes
      if (strcmp(categorie_actuelle, categorie_recherchee) == 0) {
         printf("Recettes dans la categorie \"%s\" :\n", categorie -> nom_categorie);
         struct Recette * recette = categorie -> liste_recette;
         while (recette != NULL) {
            printf("- %s\n", recette -> nom_recette);
            recette = recette -> recette_suivante;
         }
         return; // Terminer la fonction après avoir affiche les recettes
      }
      categorie = categorie -> categorie_suivante;
   }

   // Si la categorie n'est pas trouvee, afficher un message
   printf("Cette categorie n'existe pas\n");
}

void rechercher_par_categorie_mot_cle(Liste_categorie * liste, char * categorie, char * mot_cle) {

   // Convertir la categorie et le mot-cle saisis en minuscules pour rendre la recherche insensible a la casse
   for (int i = 0; categorie[i] != '\0'; i++) {
      categorie[i] = tolower(categorie[i]);
   }
   for (int i = 0; mot_cle[i] != '\0'; i++) {
      mot_cle[i] = tolower(mot_cle[i]);
   }
   // Parcourir la liste des categories pour trouver la correspondance
   struct Categorie * current_cat = liste -> categorie_head;
   int found = 0;
   while (current_cat != NULL) {
      // Comparer les noms de categories (en minuscules) pour trouver la correspondance
      if (strcmp(categorie, current_cat -> nom_categorie) == 0) {
         found = 1;
         printf("Recettes dans la categorie '%s' contenant le mot-cle '%s':\n", current_cat -> nom_categorie, mot_cle);
         // Afficher les recettes de cette categorie contenant le mot-cle
         struct Recette * current_recette = current_cat -> liste_recette;
         int recette_trouvee = 0;
         while (current_recette != NULL) {
            // Convertir le nom de la recette en minuscules pour rendre la recherche insensible a la casse
            char nom_recette_lower[50];
            strcpy(nom_recette_lower, current_recette -> nom_recette);
            for (int i = 0; nom_recette_lower[i] != '\0'; i++) {
               nom_recette_lower[i] = tolower(nom_recette_lower[i]);
            }
            // Verifier si le mot-cle est present dans le nom de la recette
            if (strstr(nom_recette_lower, mot_cle) != NULL) {
               printf("- %s\n", current_recette -> nom_recette);
               recette_trouvee = 1;
            }
            current_recette = current_recette -> recette_suivante;
         }
         // Si aucune recette correspond au mot-cle
         if (!recette_trouvee) {
            printf("Aucune recette ne correspond au mot-cle '%s' dans la categorie '%s'.\n", mot_cle, categorie);
         }
         break;
      }
      current_cat = current_cat -> categorie_suivante;
   }

   if (!found) {
      printf("La categorie '%s' n'existe pas.\n", categorie);
   }
}
