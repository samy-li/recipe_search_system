#include <CUnit/Basic.h>
#include "liste.h"


int main(){


   // Declaration des fonctions de test
   void test_ajouter_categorie();
   void test_ajouter_recette_a_categorie();
   void test_rechercher_par_categorie();
   void test_rechercher_par_categorie_mot_cle();
   void test_trier_liste_categorie();


   // Fonction d'initialisation du suite de tests
   int initialiser_suite(void) {
       return 0;
   }

   int nettoyer_suite(void) {
      return 0;
   }
   if (CUE_SUCCESS != CU_initialize_registry())

   CU_basic_set_mode(CU_BRM_VERBOSE);
   CU_basic_run_tests();
    
   CU_cleanup_registry();
    
   return CU_get_error();
}
