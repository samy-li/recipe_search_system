# Description

Le logiciel  permet rechercher des recettes dans une banque de données de recettes. Il offre une interface en ligne de commande où les utilisateurs peuvent saisir des instructions de recherche pour trouver des recettes en fonction de catégories spécifiques ou de mots-clés. De plus, il permet de générer des statistiques sur les recherches effectuées.

## Installation 

1. Assurez-vous d'avoir installé Git sur votre système. Si ce n'est pas déjà fait, vous pouvez le faire en utilisant la commande suivante sur Linux : ``sudo apt-get install git``

2. Clonez le dépôt GitLab du projet en utilisant la commande suivante :
   ``git clone https://gitlab.info.uqam.ca/limani.samy/inf3135-hiver2024-tp3/``



## Compilation

1. Assurez-vous d'avoir installé GCC (GNU Compiler Collection) sur votre système.

2. Naviguez vers le répertoire où vous avez cloné le dépôt du projet.

3. Utilisez le Makefile fourni pour compiler le programme en exécutant la commande suivante :
  ``make``
  ou vous pouvez le compiler manuellement à l'aide la commande:
  ``gcc main.c liste.c stats.c -o main``


Cela va compiler le programme et générer un exécutable nommé `main`.

## Utilisation du programme

Une fois que vous avez compilé le programme, vous pouvez l'exécuter en utilisant la commande suivante :
  ``./main <nom_fichier_banque_de_recettes.txt``
Vous pouvez aussi exécuter le programme en activant les statistiques en spécifiant l'option `-S`, un fichier sera généré pour les contenir en utilisant de la commande suivant:
   ``./main <nom_fichier_banque_de_recettes.txt -S <fichier_sortie_statitiques.txt`` 









