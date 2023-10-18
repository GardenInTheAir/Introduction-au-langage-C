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
* [X] Le dépôt contient au moins un fichier `.gitignore`.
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


**Instruction générale pour compiler et exécuter le programme `mystery.c` si vous aimerez l'essayer par vous-même :**
1. Déplacez-vous dans le dossier `inf3135-aut2023-tp1` du dépôt cloné en question 1.
2. Avec un click droit, choisissez ouvrir dans un terminal.
3. Tappez la commande `make mystery`.

Cette commande va vous créer un fichier exécutable nommé `mystery`. Encore dans le terminal, vous allez exécuter ce dernier. Vous avez deux options :
1. Tapez la commande `echo '     Here's a phrase with a tabulation at the beginning!' | ./mystery`. Ceci vous donne le résultat suivant :
	

```sh
$ echo '      Here's a phrase with a tabulation at the beginning!' | ./mystery
Here's a phrase with a tabulation at the beginning!
```

2. Tapez la commande `./mystery`seule dans le terminal. Ceci va vous donner l'option d'entrer plusieurs lignes une à la suite de l'autre sans devoir retaper la commande `echo` avec la commande `./mystery`. Donc, pour terminer l'exécution du programme et sortir, il vous suffit de tapez `Ctrl+D`. Voici un exemple de l'exécution pour cette deuxième option :

```sh
$ ./mystery
     Here's a phrase with a tabulation at the beginning!
Here's a phrase with a tabulation at the beginning!
			3 tabulations at the beginning and the end!			
3 tabulations at the beginning and the end!
```

Donc, dans cette dernière option, la phrase que vous entrez est modifiée et imprimée sur la ligne suivante et le programme attend que vous entriez une nouvelle phrase. Ça continue de rouler jusqu'à ce que vous tapiez `Ctrl+D`.

## Solution de la question 3

Pour cette question, on parle du programme hw.c qui trouve et affiche un mot caché dans une grille carré d'ordre 1 à 12 inclusivement.

Premièrement, pour compiler le programme, dans le même dossier du dépôt cloné `inf3135-aut2023-tp1`, ouvrez un terminal et tapez la commande `make hw`. Ceci va vous créer un fichier exécutable nommé `hw`.

Deuxièmement,  pour  l'exécution,  vous  avez  besoin  d'un  fichier  de  données  pour  alimenter  votre  grille  et  pour  récupérer  les  mots  à  chercher  à  l'intérieur.  Vous  pouvez  trouver  des  fichiers  de  données  fournies  dans  le  dossier  `exemples`.  Voici  comment  vous  pouvez  utiliser  ces  fichiers  pour  exécuter  le  programme  en  restant  dans  le  répertoire `inf3135-aut2023-tp1`:

```sh
$ cat ./examples/5x5hw.txt | ./hw
ZZZZ
```
Donc, en fournissant le fichier `5x5hw.txt` en entrée standard, le programme le lit, puis vous affiche le mot caché, qui est "ZZZZ" dans l'exemple présenté.

Pour comprendre le fonctionnement  du programme et comment il trouve ce mot, voici le format d'un des fichiers d'entrées `5x5hw.txt` utilisés pour l'exemple d'exécution ci-haut :

```sh
AJIII
ZAFZK
ZZAEL
GGHAE
DCCCB
AAAAB
CCCD
EEF
GGH
IIIJ
KL
```

Grâce à la première ligne, on trouve que l'ordre de la grille est 5 parce que la ligne à 5 lettres. Et puisque nos grilles sont toujours carrées selon les conditions du programme, on sait que les premières 5 lignes construient notre grille 5x5. À partir de la ligne 6 jusqu'à la dernière ligne, c'est la liste de mots à éliminer dans la grille pour pouvoir trouver le mot caché. Autres conditions des grilles :
* les mots s'y trouvent seulement une fois.
* aucun mot n'est supperposé sur d'autres. Donc, une fois un mot est trouvé, ses lettres sont éliminées de la grille.
* les mots s'y trouvent à l'horizontale ou à la verticale ou en diagonale, à l'endroit ou à l'envers.
* les lettres sont seulement des lettres majuscules.

Les fichiers fournis pour l'exécution du programme vont toujours respecter ces conditions.

## Solution de la question 4

Pour ce programme, on essaie de dessiner des chemins de Motzkin en SVG. Pour ce faire, on a le programme `motzkin.c` qui prend un chemin en paramètre et crée un fichier .svg avec le graphique du chemin fourni. Bien sûr certaines conditions s'appliquent! Je vais vous en parle suite à la présentation de la compilation et de l'exécution du programme.

Pour la compilation, tout comme les questions précédentes, en vous plaçant dans le dossier `inf3135-aut2023-tp1`, vous ouvrez un terminal et vous tapez `make motzkin.c`. Vous allez alors trouver l'exécutable `motzkin` créé tout de suite. 

Pour l'exécuter, vous devez fournir un chemin en paramètre comme ainsi `./motzkin CHEMIN > filename.svg`.

Les conditions suivantes sont à respecter pour que le programme s'exécute:
* vous devez absolument fournir un chemin.
* un chemin peut être constitué seulement des déplacements suivant s: `u` pour un déplacement nord-est des coordonnées `(1,1)`, `r`pour un déplacement est de coordonnées `(1,0)` et `d`pour un déplacement sud-est `(1,-1)`. 
* un chemin ne peut pas allez en bas du segment `(0,0)` et `(n,0)` où `n` est la longueur du chemin.
* un chemin doit se terminer au point `(n,0)`
* un chemin ne doit pas être plus long que 40.

Maintenant que vous savez les conditions d'exécution, voici quelques exemples d'utilisations erronées :

```sh
$ ./motzkin > filename.svg
error: wrong number of arguments
NAME
    ./mzk - draw a Motzkin path

SYNOPSIS
    ./mzk STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
$ ./motzkin 0 0ee ubhb > filename.svg
error: wrong number of arguments
NAME
    ./mzk - draw a Motzkin path

SYNOPSIS
    ./mzk STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
$ ./motzkin uuufssd > filename.svg
error: unrecognized step f
NAME
    ./mzk - draw a Motzkin path

SYNOPSIS
    ./mzk STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
$ ./motzkin uuurrrrrrrdddddddddddddrrrrrrrrrrruuuuuuuudddddddddrrrrrrrrrdd > filename.svg
error: the path cannot be wider than 40
NAME
    ./mzk - draw a Motzkin path

SYNOPSIS
    ./mzk STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
$ ./motzkin uuurrr > filename.svg
error: the path cannot end above the horizontal axis
NAME
    ./mzk - draw a Motzkin path

SYNOPSIS
    ./mzk STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
$ ./motzkin uudddduu > filename.svg
error: the path cannot go below the horizontal axis
NAME
    ./mzk - draw a Motzkin path

SYNOPSIS
    ./mzk STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
```
Ceci fait un résumé de tous les types d'erreurs qui peuvent être produits. Maintenant, voici quelques exemples d'utilisation corrects :

```sh
$ ./motzkin udrrud > filename.svg
$ ./motzkin urdrr > filename.svg
```

