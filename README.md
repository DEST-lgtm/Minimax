# Morpion Minimax en C

Petit jeu de morpion (grille 3×3) en C, jouable dans le terminal.  
On peut jouer contre un autre joueur ou contre l’ordinateur, soit en mode facile (coups aléatoires), soit en mode expert avec l’algorithme Minimax.

C’est un projet universitaire réalisé en groupe.

## Objectif

Programmer un morpion complet et comprendre comment une IA peut explorer tous les coups possibles pour ne jamais perdre.

## Fonctionnalités

- Partie à deux joueurs (humain contre humain)
- Partie contre l’ordinateur :
  - niveau facile : l’ordinateur joue une case libre au hasard
  - niveau expert : l’ordinateur utilise Minimax (il ne perd jamais)
- Choix du joueur qui commence
- Affichage des scores (victoires et matchs nuls)
- Affichage des règles
- Gestion des erreurs de saisie (case déjà prise, entrée invalide…)

Les cases sont numérotées ainsi :

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

## Organisation des fichiers

```
morpion/
├── main.c              Point d’entrée, boucle sur le menu
├── morpion.h           Constantes et types communs
├── menu.c / menu.h     Menu, choix du niveau, scores, règles
├── interface.c / .h    Grille, affichage, saisie des coups
├── regles.c / .h       Détection des victoires et matchs nuls
├── ia.c / ia.h         Minimax et choix du meilleur coup
├── partie.c / .h       Déroulement des parties
├── Makefile
├── README.md
├── tests/
│   ├── plan_tests.md
│   └── ia_vs_ia.c
└── docs/
    ├── arbre_decision.md
    ├── support_presentation.md
    └── rapport_tests.md
```

## Prérequis

- Un compilateur C compatible C99 (gcc recommandé)
- L’outil `make`

## Compilation

```sh
make          # compile le programme principal → exécutable « morpion »
make clean    # supprime les fichiers objets et l’exécutable
```

Options utilisées : `-Wall -Wextra -std=c99`.

Pour compiler le programme de test IA contre IA :

```sh
make ia_vs_ia
```

## Exécution

```sh
./morpion
```

ou

```sh
make run
```

Le menu propose ensuite les différents modes de jeu.

## Modes de jeu

1. **Contre l’ordinateur**  
   On choisit le niveau (facile ou expert) et qui commence.  
   En niveau expert, l’IA utilise Minimax et force au minimum le match nul.

2. **À deux joueurs**  
   Les deux participants jouent à tour de rôle sur le même clavier.

3. **Règles**  
   Affiche un rappel des règles du morpion.

4. **Quitter**

## Minimax (résumé)

L’algorithme explore tous les coups possibles jusqu’à la fin de la partie.  
À chaque position terminale on attribue un score :

- victoire de l’IA : `10 - profondeur`
- victoire de l’humain : `profondeur - 10`
- match nul : `0`

L’IA maximise ce score, l’adversaire est supposé le minimiser.  
Le détail de l’arbre de décision se trouve dans `docs/arbre_decision.md`.

## Auteurs

Projet réalisé dans le cadre d’un travail universitaire en groupe.
