[Uploading documentation_modules.md…]()
# Documentation des modules (livrable L8)

Cinq lignes d'explication par module, d'après le code. Chaque auteur doit pouvoir expliquer son module
(cahier des charges 9.3) : ce document est une base à relire et à compléter par les auteurs.

## morpion.h (Alao AMOUSSA)
1. Fichier d'en-tête commun, inclus par tous les modules.
2. `TAILLE` vaut 3 : la grille est un tableau `char grille[TAILLE][TAILLE]`.
3. `VIDE`, `JOUEUR_X` et `JOUEUR_O` sont les trois valeurs possibles d'une case.
4. `EN_COURS`, `VICTOIRE_X`, `VICTOIRE_O` et `MATCH_NUL` sont les résultats possibles d'une partie.
5. Il ne contient que des constantes, pas de fonction.

## main.c (Alao AMOUSSA)
1. Point d'entrée du programme : il initialise le hasard avec `srand(time(NULL))`.
2. Il crée le tableau `score[3]` (victoires du joueur, victoires de l'ordinateur ou du joueur 2, nuls).
3. Il boucle sur `afficher_menu()` et lance le mode choisi : contre l'ordinateur, à deux, règles ou quitter.
4. Après chaque partie il affiche le score, puis `proposer_rejouer()` décide de rejouer (mêmes réglages) ou de revenir au menu.
5. Il ne contient aucune logique de jeu : tout est dans les autres modules.

## interface.c / interface.h (Destil AGUEDJO)
1. `afficher_grille()` montre la grille : numéro de case en jaune si libre, X en bleu, O en rouge (codes couleur ANSI).
2. `initialiser_grille()` met les 9 cases à `VIDE` ; `case_libre()` et `jouer_coup()` vérifient et placent un coup.
3. `saisir_coup()` lit une ligne avec `fgets`, la convertit avec `sscanf` et redemande tant que la saisie n'est pas un numéro de 1 à 9 libre.
4. Des fonctions auxiliaires vérifient la longueur de la ligne et sa conversion avant d’accepter le coup ; les lettres, nombres hors limites et cases occupées sont refusés.
5. À la fin des entrées (Ctrl+D), `saisir_coup()` renvoie 0 au lieu de boucler.

## regles.c / regles.h (Rayane BADAROU)
1. `a_gagne()` teste les lignes, les colonnes et les deux diagonales avec des boucles sur `TAILLE`.
2. `grille_pleine()` renvoie 1 s'il ne reste aucune case `VIDE`.
3. `etat_partie()` renvoie `EN_COURS`, `VICTOIRE_X`, `VICTOIRE_O` ou `MATCH_NUL`.
4. Elle teste la victoire avant la grille pleine : un alignement au 9e coup est une victoire et non un match nul.
5. `nombre_cases_libres()` compte les cases vides.

## ia.c / ia.h (Alao AMOUSSA)
1. `minimax()` est récursive : cas de base = victoire (`10 - profondeur`), défaite (`profondeur - 10`) ou grille pleine (0).
2. L'ordinateur maximise la note (MAX), l'humain la minimise (MIN) ; `evaluer_coup()` joue un coup, note la position et l'annule.
3. `meilleur_coup()` essaie les cases de 1 à 9 et garde la première qui a la meilleure note (comportement déterministe, EF-45).
4. Le compteur `compteur_positions`, seule variable globale du projet (`static`), compte les appels à `minimax()`.
5. `positions_explorees()` le lit et `reinitialiser_compteur()` le remet à zéro (549 945 positions sur grille vide).

## menu.c / menu.h (KLIKPEZO Rosol)
1. `afficher_menu()` affiche les quatre options et renvoie un choix valide de 1 à 4 ; le menu est réaffiché après chaque erreur.
2. `choisir_niveau()` renvoie 1 (facile) ou 2 (expert) ; `choisir_premier_joueur()` renvoie 1 (humain) ou 2 (ordinateur), le « hasard » étant tiré avec `rand()`.
3. `proposer_rejouer()` demande après chaque partie de rejouer ou de revenir au menu (EF-03).
4. `afficher_score()` affiche le score cumulé et `afficher_regles()` les règles avec la numérotation des cases.
5. Si les entrées se terminent (Ctrl+D), la lecture ferme le programme proprement.

## partie.c / partie.h (Fawaz AMOUSSA)
1. `partie_contre_ia()` déroule une partie : l'humain joue X, l'ordinateur joue O, `premier` dit qui joue en premier.
2. Au niveau 1, l'ordinateur joue `coup_aleatoire()` (case libre au hasard) ; au niveau 2, il joue `meilleur_coup()` et le programme affiche les positions explorées.
3. `partie_a_deux()` enchaîne les tours de X et de O (X commence).
4. À la fin, le résultat est annoncé (« Victoire de X ! », « Victoire de O ! » ou « Match nul ! ») et le tableau `score` est mis à jour.
5. `coup_aleatoire()` ne choisit que des cases libres et renvoie 0 si la grille est pleine.

## Makefile (Alao AMOUSSA)
1. `make` compile les 6 fichiers `.c` avec `gcc -Wall -Wextra -std=c99` et crée `morpion`.
2. `make run` lance le jeu, `make clean` supprime les fichiers générés.
3. `make ia_vs_ia` compile et lance le test IA contre IA.
4. `make test` lance tous les tests et vérifie que chaque test du plan a été exécuté.
5. Les options `-MMD -MP` font recompiler un `.c` quand un `.h` change.

## Rappel : commentaire d'en-tête des fonctions
La convention 7.5 du cahier (modèle de l'annexe B : Fonction, Rôle, Paramètres, Retour) est appliquée dans
`ia.c`, `regles.c`, `menu.c`, `main.c` et pour les fonctions ajoutées de `partie.c`. Elle reste à compléter dans
`interface.c` et dans `partie_contre_ia()` (fichiers repris tels que fournis par l'équipe).
