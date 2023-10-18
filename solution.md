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
* [X] Le fichier `Makefile` permet de compiler les solutions
* [X] Les sections incomplètes de ce fichier ont été complétées.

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

1. Décrivez en une phrase ce que fait le programme `mystery`. Formulez votre réponse de façon précise.
	> Ce programme lit des lignes de l'entrée standard jusqu'à la rencontre du fin d'entrée (Ctrl+D sur Linux), puis enlève les whitespaces (comme les tabulations, les espaces, les nouvelles lignes, etc.) qui s'y trouvent au début et à la fin de chaque ligne.
2. Complétez le fichier `mystery.bats` avec des tests qui illustrent le fonctionnement du programme. Assurez-vous de couvrir une bonne diversité de scénarios (nombre d'arguments passés au programme, entrée ou non dans chacune des boucles `while` du programme, cas limites). Assurez-vous que la réponse en 1) est cohérente avec vos tests.
	> Voir le fichier `mystery.bats`. J'ai mis des cas de tests d'utilisation comme des tests pour enlever des espaces et des tabulations, pour enlever des whitespaces au début seulement, à la fin seulement et aux deux places sans modifier le contenue de la phrase, etc. Je voulais mettre un test pour le cas où on dépasse le tampon alloué pour la ligne récuperée à l'entrée standard, mais je ne peut pas comparer son output dans un test, car dans le programme original, il n'y a pas de validation pour cette longueur.
3. Réécrivez (factorisez) le programme afin qu'il soit plus facile à comprendre, en renommant les fonctions et les variables utilisées, en divisant la fonction `mystery` en plusieurs petites fonctions, en ajoutant des _docstrings_ qui expliquent les paramètres des fonctions, etc. Assurez-vous que les tests réussissent encore, quitte à en ajouter au besoin. Attention! le comportement du programme doit demeurer exactement le même qu'avant la réécriture du code.
	> Voir le fichier `mystery.c` pour voir la nouvelle version réfactorisé du programme. J'ai séparé la fonction mystery en deux selon son rôle (suppression au début ou à la fin de la ligne) avec des noms significatifs, renommé les variables (p. ex. au lieu de char b[4096], j'ai mis char inputLine[4096]), etc.

## Solution de la question 3

À compléter.

## Solution de la question 4

À compléter.
