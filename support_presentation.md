# Support de présentation – Morpion Minimax

## 1. Présentation générale

Projet universitaire de jeu de morpion (tic-tac-toe) en langage C.  
Le programme permet de jouer dans le terminal, soit contre un autre joueur, soit contre l’ordinateur (niveau facile ou expert avec Minimax).

## 2. Problématique

Comment programmer une intelligence artificielle capable de jouer parfaitement au morpion, c’est-à-dire de ne jamais perdre, en explorant tous les coups possibles ?

## 3. Objectifs

- Réaliser un jeu de morpion complet et jouable.
- Implémenter l’algorithme Minimax.
- Organiser le code de façon modulaire (plusieurs fichiers .c / .h).
- Proposer deux niveaux de difficulté.
- Fournir une documentation claire pour la remise et la présentation.

## 4. Architecture

```
morpion/
├── main.c          → point d’entrée, boucle menu
├── morpion.h       → constantes et types communs
├── menu.c / .h     → affichage du menu, choix, scores, règles
├── interface.c / .h→ grille, saisie, affichage
├── regles.c / .h   → victoire, match nul, état de la partie
├── ia.c / .h       → Minimax et choix du meilleur coup
├── partie.c / .h   → déroulement des parties
├── Makefile
├── README.md
├── tests/
└── docs/
```

Chaque module a une responsabilité précise. Les dépendances sont limitées et contrôlées.

## 5. Explication de Minimax

Minimax explore l’arbre des coups possibles jusqu’à la fin de la partie.

- L’IA maximise son score.
- On suppose que l’adversaire minimise le score de l’IA.

Évaluation dans notre code :
- Victoire IA : `10 - profondeur`
- Victoire humain : `profondeur - 10`
- Match nul : `0`

La profondeur favorise les victoires rapides.  
Aucun élagage alpha-bêta n’a été ajouté (inutile sur un 3×3).

## 6. Fonctionnement des modules

| Module      | Rôle principal                                      |
|-------------|-----------------------------------------------------|
| menu        | Navigation, choix du niveau et du premier joueur    |
| interface   | Affichage de la grille et saisie des coups          |
| regles      | Détection des victoires et des matchs nuls          |
| ia          | Calcul du meilleur coup (aléatoire ou Minimax)      |
| partie      | Enchaînement des tours et mise à jour des scores    |

## 7. Tests réalisés

Un plan de tests détaillé se trouve dans `tests/plan_tests.md`.  
Il couvre le lancement, le menu, la saisie, les victoires, les matchs nuls, les deux niveaux d’IA et la gestion des erreurs.

Un programme `tests/ia_vs_ia.c` permet de faire s’affronter deux IA Minimax.

## 8. Résultats

- Le programme compile avec les options `-Wall -Wextra -std=c99`.
- L’IA Minimax ne perd jamais (elle force au moins le match nul).
- Le niveau facile joue de façon aléatoire parmi les cases libres.
- L’interface terminal reste simple et utilisable.

## 9. Conclusion

Le projet montre qu’il est possible, avec un algorithme classique et un code modulaire, de réaliser une IA parfaite pour le morpion.  
Le travail a permis de mettre en pratique la séparation des responsabilités, la gestion d’un projet multi-fichiers et l’implémentation d’un algorithme d’exploration d’arbre.
