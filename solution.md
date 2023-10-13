# Solution du travail pratique 1

## Identification

Nour Abdou (ABDN81590007)

## Vérifications et état du projet

Indiquez tous les éléments qui ont été complétés dans la liste ci-bas en
insérant un `X` entre les crochets. Si un élément n'a pas été complété,
expliquez pourquoi (supprimer ce paragraphe lors de la remise).

* [X] Le nom du dépôt GitLab est exactement `inf3135-aut2023-tp1`
* [X] L'URL du dépôt GitLab est exactement (remplacer `utilisateur` par votre
  nom identifiant GitLab) `https://gitlab.info.uqam.ca/utilisateur/inf3135-aut2023-tp1`
* [X] Les utilisateurs `blondin_al` et `dogny_g` ont accès au projet en mode
  *Developer*
* [X] Le dépôt GitLab est un *fork* de [ce
  dépôt](https://gitlab.info.uqam.ca/inf3135-aut2023/inf3135-aut2023-tp1)
* [X] Le dépôt GitLab est privé
* [ ] Le dépôt contient au moins un fichier `.gitignore`.
* [ ] Le fichier `Makefile` permet de compiler les solutions
* [ ] Les sections incomplètes de ce fichier ont été complétées.

## Solution de la question 1

Ce programme calcule le factoriel d'un nombre entré en paramètre. Pour compiler le programme, il faut :

1. Ouvrir un terminal.
2. Tapper la commande `git clone https://gitlab.info.uqam.ca/abdou.nour/inf3135-aut2023-tp1.git`.
3. Entrer dans le repértoire `inf3135-aut2023-tp1` téléchargé avec la commande `cd inf3135-aut2023-tp1`.
4. Tapper la commande `make factorial`.

Maintenant que le programme est compilé, vous pouvez l'éxécuter en tappant la commande `./factorial <argument>` dans un terminal et en remplaçant le `<argument>` par le nombre pour lequel vous voulez calculer le factoriel.

Vous pouvez calculer le factoriel pour les nombre de 0 à 20 inclusivement. Tout autre nombre entré à l'extérieur de cet intervale ne sera pas accepté et le programme va arrêter avec un erreur. De plus, vous pouvez seulement calculer un nombre à la fois. Donc, si vous entrez plusieurs nombre à la fois ou vous n'entrez aucun nombre, le programme va aussi arrêter l'exécution et va vous sortir un message d'erreur.

Voici quelques exemples de bonne exécution qui montrent une utilisation correcte du programme :

```sh
$ ./factorial 0
1
$ ./factorial 20
2432902008176640000
$ ./factorial 9
362880
```

Dans le cas où vous entrez un argument non valide ou plusieurs arguments en même temps, le programme va arrêter et va afficher un erreur significatif pour vous indiquer pourquoi il ne peut pas être exécuté. Alors, voici quelques exemples d'utilisations erronnées du programme :

```sh
$ ./factorial
error: Exactly one argument must be provided
$ ./factorial 1 2 4
error: Exactly one argument must be provided
$ ./factorial -12
error: The argument must be an integer between 0 and 20
$ ./factorial 21
error: The argument must be an integer between 0 and 20
$ ./factorial b
error: The argument must be an integer between 0 and 20
```

## Solution de la question 2

À compléter.

## Solution de la question 3

À compléter.

## Solution de la question 4

À compléter.
