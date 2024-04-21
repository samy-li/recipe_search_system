#include "CUnit/Basic.h"
#include "liste.h"
#include "stats.h"
#include <stdio.h>





   // Declaration des fonctions de test
void test_ajouter_categorie();
void test_ajouter_recette_a_categorie();
void test_rechercher_par_categorie();
void test_rechercher_par_categorie_mot_cle();
void test_trier_liste_categorie();
void test_liberer_liste_categorie();
void test_initialiser_liste_categorie();
void test_initialiser_statistiques();
void test_calcul_nbr_categories();
void test_initialiser_statistiques();
void test_calcul_nbr_categories();
void test_mettre_ajour_statistiques();
void test_ecrire_statistiques_fichier();
void test_cat_avec_plus_grand_nbr_recette();
void test_recette_la_plus_longue();


   // Fonction d'initialisation du suite de tests
int initialiser_suite(void) {
   return 0;
}

int nettoyer_suite(void) {
   return 0;
}

int main(){
   CU_initialize_registry();
   CU_basic_set_mode(CU_BRM_VERBOSE);
   CU_pSuite suite = CU_add_suite("Tests unitaires", initialiser_suite, nettoyer_suite);
   // Ajout des tests a la suite
   CU_add_test(suite, "test_ajouter_categorie", test_ajouter_categorie);
   CU_add_test(suite, "test_ajouter_recette_a_categorie", test_ajouter_recette_a_categorie);
   CU_add_test(suite, "test_rechercher_par_categorie_mot_cle", test_rechercher_par_categorie_mot_cle);
   CU_add_test(suite, "test_trier_liste_categorie", test_trier_liste_categorie);
   CU_add_test(suite, "test_liberer_liste_categorie", test_liberer_liste_categorie);
   CU_add_test(suite, "test_initialiser_liste_categorie", test_initialiser_liste_categorie);
   CU_add_test(suite, "test_initialiser_statistiques", test_initialiser_statistiques);
   CU_add_test(suite, "test_calcul_nbr_categories",test_calcul_nbr_categories);
   CU_add_test(suite, "test_mettre_ajour_statistiques", test_mettre_ajour_statistiques);
   CU_add_test(suite, "test_ecrire_statistiques_fichier", test_ecrire_statistiques_fichier);
   CU_add_test(suite, "test_cat_avec_plus_grand_nbr_recette", test_cat_avec_plus_grand_nbr_recette);
   CU_add_test(suite, "test_recette_la_plus_longue", test_recette_la_plus_longue);


   CU_basic_set_mode(CU_BRM_VERBOSE);
   CU_basic_run_tests();
    
   CU_cleanup_registry();
    
   return CU_get_error();
}

void test_ajouter_categorie() {
   Liste_categorie liste;
   initialiser_liste_categorie(&liste);

   ajouter_categorie(&liste, "poisson");
   ajouter_categorie(&liste, "viande");

   CU_ASSERT_EQUAL(liste.size, 2);
   
   CU_ASSERT_STRING_EQUAL(liste.categorie_head->nom_categorie, "viande");
   CU_ASSERT_STRING_EQUAL(liste.categorie_head->categorie_suivante->nom_categorie, "poisson");
   liberer_liste_categorie(&liste);
}

void test_ajouter_recette_a_categorie() {
   Liste_categorie liste;
   initialiser_liste_categorie(&liste);

   ajouter_categorie(&liste, "viande");
   ajouter_categorie(&liste, "poulet");
   ajouter_recette_a_categorie(&liste, "viande", "Boeuf Bourguignon");
   ajouter_recette_a_categorie(&liste, "poulet", "Poulet au curry");

   CU_ASSERT_STRING_EQUAL(liste.categorie_head->liste_recette->nom_recette, "Poulet au curry");
   CU_ASSERT_STRING_EQUAL(liste.categorie_head->categorie_suivante->liste_recette->nom_recette, "Boeuf Bourguignon");

   liberer_liste_categorie(&liste);
}



void test_rechercher_par_categorie_mot_cle() {
    Liste_categorie liste;
    initialiser_liste_categorie(&liste);

    ajouter_categorie(&liste, "Viande");
    ajouter_recette_a_categorie(&liste, "Viande", "Boeuf Bourguignon");
    ajouter_recette_a_categorie(&liste, "Viande", "Poulet au curry");

    liberer_liste_categorie(&liste);
}

void test_trier_liste_categorie() {
    Liste_categorie liste;
    initialiser_liste_categorie(&liste);

    ajouter_categorie(&liste, "viande");
    ajouter_categorie(&liste, "bbq");
    ajouter_categorie(&liste, "soupe");

    trier_liste_categorie(&liste);

    CU_ASSERT_STRING_EQUAL(liste.categorie_head->nom_categorie, "bbq");
    CU_ASSERT_STRING_EQUAL(liste.categorie_head->categorie_suivante->nom_categorie, "soupe");
    CU_ASSERT_STRING_EQUAL(liste.categorie_head->categorie_suivante->categorie_suivante->nom_categorie, "viande");


    liberer_liste_categorie(&liste);
}

void test_liberer_liste_categorie() {
    
   Liste_categorie liste;
   initialiser_liste_categorie(&liste);

    
   ajouter_categorie(&liste, "Category1");
   ajouter_categorie(&liste, "Category2");
   ajouter_categorie(&liste, "Category3");

    
   liberer_liste_categorie(&liste);

    
   CU_ASSERT_PTR_NULL(liste.categorie_head); 
   CU_ASSERT_EQUAL(liste.size, 0); 
}

void test_initialiser_liste_categorie() {
   
    Liste_categorie liste;
    initialiser_liste_categorie(&liste);

    
    CU_ASSERT_PTR_NULL(liste.categorie_head); 
    CU_ASSERT_EQUAL(liste.size, 0); 
}

void test_initialiser_statistiques() {
   Statistiques stats;
   initialiser_statistiques(&stats);


   CU_ASSERT_EQUAL(stats.nbr_ligne_fichier, 0);
   CU_ASSERT_EQUAL(stats.nbr_mot_sans_dbln, 0);
   CU_ASSERT_EQUAL(stats.nbr_mot_avec_dbln, 0);
   CU_ASSERT_EQUAL(stats.lettre_plus_freq, '?');
   CU_ASSERT_EQUAL(stats.nbr_categories, 0);
   CU_ASSERT_EQUAL(stats.nbr_recettes, 0);
   CU_ASSERT_STRING_EQUAL(stats.cat_avec_plus_recettes, "?");
   CU_ASSERT_STRING_EQUAL(stats.recette_plus_longue, "?");
}

void test_calcul_nbr_categories() {
   Liste_categorie liste;
   initialiser_liste_categorie(&liste);

   ajouter_categorie(&liste, "bbq");
   ajouter_categorie(&liste, "soupe");
   ajouter_categorie(&liste, "poisson");

   int nbr_categories = calcul_nbr_categories(liste);

   CU_ASSERT_EQUAL(nbr_categories, 3);

   liberer_liste_categorie(&liste);
}

void test_mettre_ajour_statistiques() {
   Statistiques stats;
   initialiser_statistiques(&stats);
 
   mettre_ajour_statistiques(&stats, 10, 5, 20, "soupe", "pho");
    
   CU_ASSERT_EQUAL(stats.nbr_ligne_fichier, 10);
   CU_ASSERT_EQUAL(stats.nbr_categories, 5);
   CU_ASSERT_EQUAL(stats.nbr_recettes, 20);
   CU_ASSERT_STRING_EQUAL(stats.cat_avec_plus_recettes, "soupe");
   CU_ASSERT_STRING_EQUAL(stats.recette_plus_longue, "pho");
}

void test_cat_avec_plus_grand_nbr_recette() {
   Liste_categorie liste;
   initialiser_liste_categorie(&liste);

   ajouter_categorie(&liste, "bbq");
   ajouter_recette_a_categorie(&liste, "bbq", "Boeuf Bourguignon");
   ajouter_recette_a_categorie(&liste, "bbq", "Steak au poivre");
   ajouter_categorie(&liste, "poisson");
   ajouter_recette_a_categorie(&liste, "poisson", "Saumon Grille");
   ajouter_categorie(&liste, "soupe");
   ajouter_recette_a_categorie(&liste, "soupe", "pho");

   char *categorie_max_recette = cat_avec_plus_grand_nbr_recette(liste);

   CU_ASSERT_STRING_EQUAL(categorie_max_recette, "bbq");

   liberer_liste_categorie(&liste);
}

void test_recette_la_plus_longue() {
   Liste_categorie liste;
   initialiser_liste_categorie(&liste);

   ajouter_categorie(&liste, "bbq");
   ajouter_recette_a_categorie(&liste, "bbq", "Boeuf Bourguignon");
   ajouter_recette_a_categorie(&liste, "bbq", "Steak au poivre");
   ajouter_categorie(&liste, "poisson");
   ajouter_recette_a_categorie(&liste, "poisson", "Saumon Grille a la sauce hollandaise");

   char *recette_longue = recette_la_plus_longue(liste);

   CU_ASSERT_STRING_EQUAL(recette_longue, "Saumon Grille a la sauce hollandaise");

   liberer_liste_categorie(&liste);
}

void test_ecrire_statistiques_fichier() {
   const char *nom_fichier = "test_stats.txt";

   Statistiques stats;
   initialiser_statistiques(&stats);
   mettre_ajour_statistiques(&stats, 10, 5, 20, "bbq", "Boeuf");

   ecrire_statistiques_fichier(nom_fichier, &stats);

   FILE *fichier = fopen(nom_fichier, "r");
   if (fichier != NULL) {
       char buffer[120];
       fgets(buffer, sizeof(buffer), fichier);
       // verfier si la premiere ligne est correcte
       CU_ASSERT_STRING_EQUAL(buffer, "Le nombre de lignes du fichier d'entrée est : 10\n");
       
       fclose(fichier);
       remove(nom_fichier);
        
    } else {
        CU_FAIL("Impossible d'ouvrir le fichier de statistiques");
    }
}


