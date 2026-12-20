# Morpion Minimax en C

Un jeu de morpion (grille 3x3) en C, qui se joue dans le terminal, avec un ordinateur qu'on ne peut pas battre : il utilise
l'algorithme **Minimax**. C'est notre projet de INGE 1 et INGE 2, réalisé à sept en deux semaines. On l'a fait pour pouvoir le
présenter à des lycéens, avec un défi simple : « essayez de battre la machine, puis on vous explique pourquoi vous n'y arriverez pas ».

## Objectif

Programmer en C pur, sans bibliothèque externe, un morpion complet avec une vraie petite IA. Au-delà du jeu, le but était
de comprendre ce qu'il y a dans une IA de décision : l'ordinateur ne devine pas, il **calcule** tous les coups possibles
jusqu'à la fin de la partie, et il choisit celui qui lui garantit le meilleur résultat.

## Comment se déroule le jeu

Au lancement, un menu propose : 1. jouer contre l'ordinateur, 2. jouer à deux, 3. voir les règles, 4. quitter.
Les cases de la grille sont numérotées de 1 à 9, et pour jouer il suffit de taper le numéro d'une case libre :

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

Quand une case est prise, le numéro est remplacé par X ou O. Dans le terminal, les X sont en rouge, les O en bleu et les séparateurs de la grille en jaune
(codes couleur ANSI). Les numéros des cases libres restent dans la couleur normale du terminal. Si on tape n'importe quoi (une lettre, un nombre hors de 1 à 9,
une case déjà occupée, une ligne très longue), le programme le refuse avec un message et redemande, il ne plante pas.
À la fin de chaque partie, le résultat est annoncé, le score est affiché, puis le programme propose de **rejouer**
(mêmes réglages) ou de **revenir au menu**.

## Les modes de jeu

- **Contre l'ordinateur.** On choisit le niveau et qui commence (nous, l'ordinateur, ou tirage au sort).
  Le joueur humain joue toujours X et l'ordinateur joue toujours O ; celui qui commence est simplement celui qui joue en premier.
  - *Niveau facile* : l'ordinateur joue une case libre au hasard.
  - *Niveau expert* : l'ordinateur utilise Minimax et ne perd jamais. Après chaque coup, le programme affiche
    le nombre de positions qu'il a étudiées (par exemple « L'ordinateur joue en 1. Positions explorees : 55504 »).
- **À deux.** Deux personnes jouent à tour de rôle sur le même clavier. X commence.
- **Le score** est cumulé tant que le programme tourne : victoires du joueur (X), victoires de l'ordinateur ou du joueur 2 (O),
  matchs nuls. Il n'est pas sauvegardé quand on ferme le programme.

## Conditions de victoire et de match nul

Un joueur gagne quand il aligne 3 de ses symboles. Il y a 8 façons de gagner : 3 lignes (1-2-3, 4-5-6, 7-8-9),
3 colonnes (1-4-7, 2-5-8, 3-6-9) et 2 diagonales (1-5-9, 3-5-7). Si les 9 cases sont remplies sans alignement, c'est un
**match nul**. Si le 9e coup crée un alignement, c'est une victoire, pas un nul.

## Comment marche Minimax

Minimax regarde tous les coups possibles à partir de la position actuelle, puis toutes les réponses de l'adversaire,
puis ses propres réponses, et ainsi de suite jusqu'à la fin de la partie. Pour comparer, il note chaque fin de partie
du point de vue de l'ordinateur :

| Fin de partie | Note |
|---|---|
| L'ordinateur gagne | `10 - profondeur` (plus la victoire est rapide, mieux c'est) |
| Match nul | `0` |
| L'humain gagne | `profondeur - 10` (une défaite tardive vaut mieux qu'une défaite rapide) |

Quand c'est à l'ordinateur de jouer, il prend la meilleure note (c'est le « Max »). Quand c'est à l'humain de jouer, on suppose
qu'il fait le pire choix pour l'ordinateur, donc la plus petite note (c'est le « Min »). La fonction `minimax()` est
**récursive** : elle s'appelle elle-même sur la position suivante, et s'arrête quand la partie est finie (victoire, défaite ou grille pleine).
`meilleur_coup()` essaie chaque case libre, demande sa note à `minimax()` et garde la meilleure.

Deux détails qui comptent : les cases sont testées de 1 à 9 et, si deux coups ont la même note, **on garde le premier trouvé**,
donc l'ordinateur joue toujours la même chose dans la même position. Et il n'y a pas d'élagage alpha-bêta : on explore tout l'arbre,
soit 549 945 positions pour le premier coup sur une grille vide. Le temps mesuré varie selon la machine : environ 55 ms lors de la dernière suite Linux et 143 ms lors du test Windows.
L'exemple détaillé avec le schéma de l'arbre est dans `docs/arbre_decision.md`.

Au morpion, deux joueurs parfaits font toujours match nul. Si l'humain joue parfaitement, c'est nul ; s'il se trompe, l'ordinateur en profite.
On l'a vérifié par le calcul : le programme `tests/ia_vs_ia.c` fait jouer l'IA contre tous les adversaires possibles, et elle ne perd aucune partie.

## Compilation et lancement

Il faut `gcc` (norme C99) et `make`. Aucune bibliothèque à installer : le programme n'utilise que la bibliothèque standard du C
et fonctionne sans connexion Internet.

```sh
make              # compile et crée l'exécutable ./morpion
make run          # compile si besoin, puis lance le jeu
make ia_vs_ia     # compile et lance le test IA contre IA
make test         # compile et lance tous les tests (il faut bash)
make clean        # supprime les fichiers générés
```

Sans `make`, on peut compiler directement avec la même commande que le cahier des charges :

```sh
gcc -Wall -Wextra -std=c99 -o morpion main.c interface.c regles.c ia.c menu.c partie.c
```

On compile avec `-Wall -Wextra -std=c99` et il n'y a aucun avertissement.
Sous Windows, le projet a été compilé et testé avec GCC via MSYS2 UCRT64, dans PowerShell intégré à VS Code. `make`, `make clean`, `make test` et le lancement de `morpion.exe` ont été vérifiés dans cet environnement. Pour `make clean` et `make test`, MSYS2 fournit les commandes Unix nécessaires (`rm`, `bash` et `timeout`).
Les couleurs ANSI sont activées dans le code et sont prévues pour les terminaux modernes, notamment le terminal intégré de VS Code et Windows Terminal. Leur rendu exact peut dépendre du terminal utilisé.

## Organisation des fichiers

```
morpion/
├── morpion.h
├── main.c
├── interface.c / interface.h
├── regles.c / regles.h
├── ia.c / ia.h
├── menu.c / menu.h
├── partie.c / partie.h
├── Makefile
├── README.md
├── tests/
│   ├── plan_tests.md
│   ├── rapport_tests.md
│   ├── ia_vs_ia.c
│   ├── test_*.c
│   ├── test_parcours.sh
│   ├── test_util.h
│   ├── couverture_plan.sh
│   └── Makefile
└── docs/
    ├── arbre_decision.md
    ├── documentation_modules.md
    └── support_presentation.pptx
```

Les modules s'appuient les uns sur les autres ainsi : `main.c` appelle `menu.c` et `partie.c`, qui s'appuient sur `interface.c`,
`regles.c` et `ia.c`. Une explication de cinq lignes par module est dans `docs/documentation_modules.md`. Le score est un tableau de 3 entiers passé par adresse : `score[0]` victoires du joueur, `score[1]` victoires de l'ordinateur,
`score[2]` matchs nuls.

## Les tests

`make test` lance les tests de chaque module (règles, interface, IA, parties), le programme `ia_vs_ia`, puis un script qui fait jouer
le vrai programme avec des saisies simulées (menu, parties, score, rejouer, 50 parties de suite, entrées aléatoires...).
`make test` vérifie aussi que **chaque test du plan** (T01 à T42) a bien été exécuté : s'il en manque un ou s'il échoue, la commande échoue.
Le détail de ce qui est prévu est dans `tests/plan_tests.md` et le résultat de chaque test, avec ce qui n'a pas été testé,
dans `tests/rapport_tests.md`.

## Limites connues

- Pas de sauvegarde du score dans un fichier, pas de mode « explication » de Minimax, pas d'élagage alpha-bêta (c'étaient des options facultatives).
- « Rejouer » relance une partie avec les mêmes réglages (même niveau, même premier joueur), même si on avait choisi le hasard.
- Le nombre de positions explorées s'affiche sans séparateur (« 55504 » et non « 55 504 »).
- Si les entrées se terminent pendant une partie contre l’ordinateur (Ctrl+D), la partie est interrompue proprement.
- La validation Windows a été effectuée avec MSYS2 UCRT64 et le terminal intégré de VS Code ; d’autres environnements Windows n’ont pas été testés.

## L'équipe

Projet réalisé à sept, avec la répartition du cahier des charges :

- Alao AMOUSSA : chef de projet, IA (Minimax), `morpion.h`, `main.c`, `Makefile`
- TOUMOUDAGOU Joanes : analyse de l'IA, arbre de décision, test IA contre IA
- Fawaz AMOUSSA : déroulé des parties, niveau facile
- Destil AGUEDJO : interface du jeu
- KLIKPEZO Rosol : menu, choix de jeu et score
- SATCHIVI Moïse : tests, documentation, présentation
- Rayane BADAROU : règles du jeu
