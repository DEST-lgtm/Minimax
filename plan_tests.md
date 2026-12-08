# Plan de tests – Morpion Minimax

Ce document décrit les tests prévus pour valider le fonctionnement du jeu.  
Les résultats réels ne sont indiqués que lorsqu’un test a effectivement été exécuté.

---

## Tests manuels (jeu principal)

### T01 – Lancement du programme
- **Objectif** : Vérifier que le programme démarre correctement.
- **Conditions initiales** : Projet compilé (`make`).
- **Étapes** : Exécuter `./morpion`.
- **Résultat attendu** : Affichage du menu principal sans erreur.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T02 – Affichage du menu
- **Objectif** : Contrôler le contenu et les options du menu.
- **Conditions initiales** : Programme lancé.
- **Étapes** : Observer le menu.
- **Résultat attendu** : Options visibles (jouer contre l’IA, jouer à deux, règles, quitter).
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T03 – Saisie des coordonnées (cases 1 à 9)
- **Objectif** : Vérifier que la saisie d’un numéro de case libre est acceptée.
- **Conditions initiales** : Partie en cours, grille vide.
- **Étapes** : Entrer un numéro entre 1 et 9 correspondant à une case libre.
- **Résultat attendu** : Le symbole du joueur apparaît sur la case choisie.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T04 – Case déjà occupée
- **Objectif** : Vérifier le refus d’un coup sur une case prise.
- **Conditions initiales** : Au moins une case déjà jouée.
- **Étapes** : Entrer le numéro d’une case déjà occupée.
- **Résultat attendu** : Message d’erreur et nouvelle demande de saisie.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T05 – Victoire du joueur X
- **Objectif** : Détecter correctement une ligne/colonne/diagonale de X.
- **Conditions initiales** : Partie en cours.
- **Étapes** : Jouer jusqu’à obtenir trois X alignés.
- **Résultat attendu** : Annonce de la victoire de X et mise à jour du score.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T06 – Victoire du joueur O
- **Objectif** : Détecter correctement une ligne/colonne/diagonale de O.
- **Conditions initiales** : Partie en cours.
- **Étapes** : Jouer jusqu’à obtenir trois O alignés.
- **Résultat attendu** : Annonce de la victoire de O et mise à jour du score.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T07 – Match nul
- **Objectif** : Détecter une grille pleine sans vainqueur.
- **Conditions initiales** : Partie en cours.
- **Étapes** : Remplir la grille sans alignement de trois symboles identiques.
- **Résultat attendu** : Annonce du match nul et mise à jour du score.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T08 – Niveau facile (IA aléatoire)
- **Objectif** : Vérifier que l’IA joue une case libre au hasard.
- **Conditions initiales** : Mode contre l’ordinateur, niveau facile.
- **Étapes** : Laisser l’IA jouer plusieurs coups.
- **Résultat attendu** : L’IA choisit toujours une case libre, sans stratégie visible.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T09 – Niveau expert (Minimax)
- **Objectif** : Vérifier que l’IA Minimax ne perd jamais.
- **Conditions initiales** : Mode contre l’ordinateur, niveau expert.
- **Étapes** : Jouer plusieurs parties en essayant de battre l’IA.
- **Résultat attendu** : L’IA gagne ou force le match nul ; elle ne perd jamais.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T10 – Gestion des erreurs de saisie
- **Objectif** : Contrôler le comportement face à des entrées invalides.
- **Conditions initiales** : Partie en cours.
- **Étapes** : Entrer des lettres, des nombres hors plage (0, 10…), des chaînes vides.
- **Résultat attendu** : Message d’erreur et nouvelle demande de saisie, sans plantage.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T11 – Choix du premier joueur
- **Objectif** : Vérifier que l’humain ou l’IA peut commencer selon le choix.
- **Conditions initiales** : Mode contre l’IA.
- **Étapes** : Choisir « humain commence » puis « IA commence ».
- **Résultat attendu** : Le premier coup est bien joué par le joueur désigné.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T12 – Retour au menu après une partie
- **Objectif** : Vérifier que le programme revient au menu après la fin d’une partie.
- **Conditions initiales** : Partie terminée.
- **Étapes** : Observer le comportement après l’annonce du résultat.
- **Résultat attendu** : Retour au menu principal, scores affichés.
- **Résultat obtenu** : —
- **Statut** : non exécuté

---

## Tests de compilation

### T13 – Compilation du programme principal
- **Objectif** : Vérifier que le projet compile sans erreur ni avertissement.
- **Conditions initiales** : Sources présentes, Makefile correct.
- **Étapes** : Exécuter `make clean && make`.
- **Résultat attendu** : Création de l’exécutable `morpion` sans warning.
- **Résultat obtenu** : —
- **Statut** : non exécuté

### T14 – Compilation du programme IA contre IA
- **Objectif** : Vérifier que `tests/ia_vs_ia.c` compile indépendamment.
- **Conditions initiales** : Fichier `tests/ia_vs_ia.c` présent.
- **Étapes** : Compiler avec le Makefile (cible `ia_vs_ia` ou équivalent).
- **Résultat attendu** : Exécutable généré sans erreur.
- **Résultat obtenu** : —
- **Statut** : non exécuté

---

