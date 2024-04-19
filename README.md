# Description

Le logiciel  permet rechercher des recettes dans une banque de données de recettes. Il offre une interface en ligne de commande où les utilisateurs peuvent saisir des instructions de recherche pour trouver des recettes en fonction de catégories spécifiques ou de mots-clés. De plus, il permet aussi  de générer des statistiques sur les recherches effectuées et les fichiers utilisés.

## Clonage du dépot

1. Assurez-vous d'avoir installé Git sur votre système. Si ce n'est pas déjà fait, vous pouvez le faire en utilisant la commande suivante sur Linux : ``sudo apt-get install git``

2. Clonez le dépôt GitLab du projet en utilisant la commande suivante :
   ``git clone https://gitlab.info.uqam.ca/limani.samy/inf3135-hiver2024-tp3/``



## Compilation

1. Assurez-vous d'avoir installé GCC (GNU Compiler Collection) sur votre système.

2. Naviguez vers le répertoire où vous avez cloné le dépôt du projet.

3. Utilisez le Makefile fourni pour compiler le programme en exécutant la commande suivante :
  ``make``
  ou vous pouvez le compiler manuellement à l'aide de la commande:
  ``gcc main.c liste.c stats.c -o main``


Cela va compiler le programme et générer un exécutable nommé `main`.

## Utilisation du programme

Une fois que vous avez compilé le programme, vous pouvez l'exécuter en utilisant la commande suivante :

  ``./main <nom_fichier_banque_de_recettes.txt``

Vous pouvez aussi exécuter le programme en activant les statistiques en spécifiant l'option `-S`, un fichier sera généré pour les contenir en utilisant de la commande suivant:

   ``./main <nom_fichier_banque_de_recettes.txt -S <fichier_sortie_statitiques.txt`` 

## Instructions de recherche

Une fois le programme lancé, vous pouvez saisir des instructions de recherche à la console. Le programme prend en charge deux types de recherche :

- Recherche par catégorie : Entrez simplement le nom de la catégorie pour afficher les recettes dans cette catégorie.
- Recherche par catégorie et mot-clé : Entrez le nom de la catégorie suivi du mot-clé, séparés par un ou plusieurs espaces. Le programme affichera les recettes dans cette catégorie contenant le mot-clé.

Le programme est insensible à la casse pour toutes les recherches.

## Tests

Le logiciel utilise la bibliothèque CUnit pour effectuer des tests unitaires afin de garantir le bon fonctionnement de ses fonctionnalités. Voici comment vous pouvez exécuter les tests unitaires :

### Installation de CUnit

Assurez-vous d'avoir CUnit installé sur votre système. Vous pouvez généralement l'installer en utilisant la commande suivante sur Linux :

```bash
sudo apt-get install libcunit1 libcunit1-dev

Ensuite, Utilisez le Makefile fourni pour compiler les tests en exécutant la commande suivante :

```bash 
make test

Cela va compiler les tests et générer un exécutable nommé ``test``.

Ensuite, lancez l'exécutable des tests en utilisant la commande suivante :

```bash
./test

Les résultats des tests seront affichés dans la console.

## Equipe
membre de l'équipe:
   -Grade: chef d'équipe
   -Nom et prénom: Limani Samy
   -Email: limani.samy@courrier.uqam.ca
   -Code permanent: LIMS85270101









