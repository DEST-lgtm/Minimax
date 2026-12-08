# Rapport de tests – Morpion Minimax

## 1. Présentation des tests

Les tests ont pour objectif de vérifier le bon fonctionnement du jeu dans ses différents modes (humain contre humain, humain contre IA facile, humain contre IA Minimax) ainsi que la robustesse face aux erreurs de saisie.

Un plan de tests détaillé est disponible dans `tests/plan_tests.md`.

## 2. Méthodologie

- Tests manuels via l’exécution du programme principal.
- Vérification de la compilation avec `make` (options `-Wall -Wextra -std=c99`).
- Contrôle des cas limites : cases déjà prises, saisies invalides, grilles pleines.
- Utilisation possible du programme `tests/ia_vs_ia.c` pour observer le comportement de deux IA Minimax.

Les résultats ne sont renseignés dans le plan de tests qu’après exécution effective.

## 3. Résultats réellement obtenus

Points déjà vérifiés lors du développement :
- Compilation sans erreur avec les options demandées.
- Détection correcte des victoires et des matchs nuls.
- Fonctionnement de l’IA Minimax (ne perd pas).

## 4. Problèmes rencontrés

- Gestion des inclusions entre modules (résolue par une organisation claire des `.h`).
- Nécessité de distinguer clairement le niveau aléatoire et le niveau Minimax.
- Mise en place d’un compteur de positions explorées pour illustrer le coût de Minimax.

## 5. Corrections apportées

- Modularisation du code (séparation menu / interface / règles / IA / partie).
- Ajout des options de compilation exigées dans le Makefile.
- Clarification des messages d’erreur de saisie.
- Suppression des versions anciennes et des fichiers de travail inutiles pour la livraison.

## 6. Bilan final

Le projet est fonctionnel et documenté.  


