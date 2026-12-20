# Rapport de tests – Morpion Minimax

Ce rapport donne le résultat **réellement obtenu** pour chaque test du plan (`tests/plan_tests.md`).
Statuts : **RÉUSSI** (exécuté, résultat attendu obtenu), **ÉCHOUÉ** (exécuté, résultat différent), **NON TESTÉ** (non exécuté, raison donnée).
Rien n'est déclaré réussi sans exécution.

## Conditions d'exécution

- Environnement principal : Linux (Ubuntu 24), gcc 13.3. Validation complémentaire : Windows avec MSYS2 UCRT64, GCC 16.2.0, PowerShell intégré à VS Code.
- Commande : `make test` à la racine. Elle compile le jeu et les tests, lance `test_regles`, `test_interface`, `test_ia`, `test_partie`,
  `ia_vs_ia` et `test_parcours.sh`, puis `couverture_plan.sh`, qui vérifie que **chaque test du plan a été exécuté et réussi**.
- Compilation : `gcc -Wall -Wextra -std=c99`, 0 avertissement, 0 erreur. Le programme est compilé avec les fichiers `interface.c`, `interface.h`,
  `partie.c` (fonction `partie_contre_ia`) et `partie.h` fournis par l'équipe.

## Résultat global

| Suite | Vérifications | Échecs |
|---|---|---|
| `test_regles` | 34 | 0 |
| `test_interface` | 16 | 0 |
| `test_ia` | 16 | 0 |
| `test_partie` | 15 | 0 |
| `ia_vs_ia` | 10 (dont 1 294 parties jouées) | 0 |
| `test_parcours.sh` (vrai programme) | 62 | 0 |
| **Total** | **153** | **0** |
| `couverture_plan.sh` | 26 tests du plan sur 26 couverts (T23 validé manuellement) | 0 manquant |

Sur les **26 tests numérotés** du cahier des charges : **26 RÉUSSI, 0 ÉCHOUÉ, 0 NON TESTÉ** (T23 validé manuellement et T23-auto vérifié automatiquement).

## Tests du cahier des charges (section 12)

### 12.1 Interface

| N° | Test | Statut | Preuve et remarques |
|---|---|---|---|
| T01 | Case valide (5) | RÉUSSI | `test_interface` : la case 5 est le centre (ligne 1, colonne 1) |
| T02 | Hors intervalle (0, 10, −3) | RÉUSSI | `test_interface` : refusées, la saisie suivante est acceptée |
| T03 | Case occupée | RÉUSSI | `test_interface` et `test_parcours` (« Cette case est deja occupee ») |
| T04 | Saisie non numérique (`abc`, `#`, Entrée seule) | RÉUSSI | `test_interface` : refusées sans plantage |
| T05 | Grille vide | RÉUSSI | `test_parcours` : lignes 1-2-3, 4-5-6, 7-8-9 visibles, lignes et séparateurs de même largeur (codes couleur ANSI retirés avant la comparaison) |

### 12.2 Règles

| N° | Test | Statut | Preuve et remarques |
|---|---|---|---|
| T10 | Victoire sur chaque ligne | RÉUSSI | `test_regles` : 3 lignes, pour X et pour O |
| T11 | Victoire sur chaque colonne | RÉUSSI | `test_regles` : 3 colonnes, pour X et pour O |
| T12 | Victoire sur chaque diagonale | RÉUSSI | `test_regles` : 2 diagonales, pour X et pour O |
| T13 | Grille pleine sans vainqueur | RÉUSSI | `test_regles` : `MATCH_NUL` |
| T14 | Grille en cours | RÉUSSI | `test_regles` : `EN_COURS` |
| T15 | Victoire sur le 9e coup | RÉUSSI | `test_regles` : `VICTOIRE_X` et non `MATCH_NUL` |

### 12.3 Intelligence artificielle

| N° | Test | Statut | Preuve et remarques |
|---|---|---|---|
| T20 | L'ordinateur gagne en un coup | RÉUSSI | `test_ia` : 3 positions, y compris « gagner plutôt que bloquer » |
| T21 | L'ordinateur bloque | RÉUSSI | `test_ia` : 3 positions |
| T22 | Double menace | RÉUSSI | `test_ia` : position où la double menace (case 9) est le seul coup gagnant, pour O puis pour X |
| T23 | Un humain joue 20 parties en essayant de gagner | **RÉUSSI** | L’équipe confirme que les 20 parties ont été jouées conformément à la consigne et que l’IA n’a perdu aucune partie ; validation humaine déclarée par l’équipe et consignée dans ce rapport |
| T23-auto | L'IA contre **tous** les adversaires possibles | RÉUSSI | `ia_vs_ia` : 1 284 parties exhaustives, 0 défaite (détail ci-dessous). Ce n'est pas un humain, mais cela couvre toutes ses stratégies |
| T24 | IA contre IA, toutes les ouvertures | RÉUSSI | `ia_vs_ia` : 9 ouvertures imposées + 1 ouverture libre, 10 parties sur 10 terminées par un match nul |
| T25 | Valeurs de référence du compteur | RÉUSSI | `ia_vs_ia` (positions, coup **et note**) : 549 945 (coup 1), 55 504 (coup 1), 59 704 (coup 5), 4 positions pour l'exemple 2.5 (coup 9, la case 6 vaut −9). Contrôlé aussi dans `test_ia`, dans le vrai programme (message affiché) et par un comptage indépendant de l'arbre complet |
| T26 | Temps de réponse inférieur à 1 s | RÉUSSI | Cas le plus long (grille vide) : 54,7 ms lors de la dernière exécution Linux de la suite de tests, mesuré avec `clock()` sur cette machine. Non mesuré sur l'ordinateur de la salle informatique |
| T27 | Niveau facile : les coups varient | RÉUSSI | `test_partie` : les 9 cases sortent sur 500 tirages ; `test_parcours` : 6 lancements du vrai programme (premiers coups dans le journal : 1 2 3 2 7 8) |

### Preuve de T23 : journal des 20 parties humaines

Parties jouées par Alao contre le niveau expert, telles que l'équipe les a décrites. Chaque partie a ensuite été rejouée avec le programme livré : les réponses de l'ordinateur et le résultat sont identiques pour les 20 parties, et aucun coup n'est impossible.

| N° | Date | Joueur | Qui commence | Coups de l'humain | Réponses de l'ordinateur | Résultat |
|---|---|---|---|---|---|---|
| 1 | 08/12/2026 | Alao | l’humain | 1, 2, 7, 6, 9 | 5, 3, 4, 8 | match nul |
| 2 | 08/12/2026 | Alao | l’humain | 2, 5, 6, 7, 9 | 1, 8, 4, 3 | match nul |
| 3 | 08/12/2026 | Alao | l’humain | 3, 4, 9, 8, 2 | 5, 1, 6, 7 | match nul |
| 4 | 08/12/2026 | Alao | l’humain | 4, 9, 2, 7, 6 | 1, 3, 5, 8 | match nul |
| 5 | 08/12/2026 | Alao | l’humain | 5, 7, 2, 6, 9 | 1, 3, 8, 4 | match nul |
| 6 | 08/12/2026 | Alao | l’humain | 6, 2, 5, 9, 7 | 3, 4, 8, 1 | match nul |
| 7 | 08/12/2026 | Alao | l’humain | 7, 9, 2, 3, 4 | 5, 8, 1, 6 | match nul |
| 8 | 08/12/2026 | Alao | l’humain | 8, 1, 5, 4, 3 | 2, 7, 9, 6 | match nul |
| 9 | 08/12/2026 | Alao | l’humain | 9, 2, 3, 4, 8 | 5, 1, 6, 7 | match nul |
| 10 | 08/12/2026 | Alao | l’humain | 5, 4, 3, 2, 9 | 1, 6, 7, 8 | match nul |
| 11 | 08/12/2026 | Alao | l’ordinateur | 2, 7, 8 | 1, 4, 5, 6 | victoire de l'ordinateur |
| 12 | 08/12/2026 | Alao | l’ordinateur | 3, 7, 9 | 1, 4, 5, 6 | victoire de l'ordinateur |
| 13 | 08/12/2026 | Alao | l’ordinateur | 4, 3, 6 | 1, 2, 5, 8 | victoire de l'ordinateur |
| 14 | 08/12/2026 | Alao | l’ordinateur | 5, 3, 4, 9 | 1, 2, 7, 6, 8 | match nul |
| 15 | 08/12/2026 | Alao | l’ordinateur | 6, 2, 8 | 1, 3, 5, 7 | victoire de l'ordinateur |
| 16 | 08/12/2026 | Alao | l’ordinateur | 7, 3, 9 | 1, 2, 5, 8 | victoire de l'ordinateur |
| 17 | 08/12/2026 | Alao | l’ordinateur | 8, 2, 4 | 1, 3, 5, 7 | victoire de l'ordinateur |
| 18 | 08/12/2026 | Alao | l’ordinateur | 9, 2, 5 | 1, 3, 7, 4 | victoire de l'ordinateur |
| 19 | 08/12/2026 | Alao | l’ordinateur | 5, 3, 4, 8 | 1, 2, 7, 6, 9 | match nul |
| 20 | 08/12/2026 | Alao | l’ordinateur | 2, 7, 9 | 1, 4, 5, 6 | victoire de l'ordinateur |

Bilan : 20 parties, 8 victoires de l'ordinateur, 0 victoire d'Alao, 12 matchs nuls. L'ordinateur n'a perdu aucune partie.

Détail de T23-auto (adversaire qui essaie toutes les cases libres à chaque tour) :

| Configuration | Parties | Victoires IA | Nuls | Défaites IA |
|---|---|---|---|---|
| IA = O, l'humain (X) commence | 569 | 386 | 183 | 0 |
| IA = O, l'IA commence | 73 | 71 | 2 | 0 |
| IA = X, l'IA commence | 73 | 71 | 2 | 0 |
| IA = X, l'adversaire commence | 569 | 386 | 183 | 0 |

### 12.4 Menu, score, robustesse

| N° | Test | Statut | Preuve et remarques |
|---|---|---|---|
| T30 | Choix de menu invalide | RÉUSSI | `test_parcours` : message d'erreur et menu réaffiché à chaque erreur |
| T31 | Rejouer après une partie | RÉUSSI | `test_parcours` : 3 parties de suite avec « rejouer », 3 grilles de départ vides |
| T32 | Score après 3 parties | RÉUSSI | `test_partie` et `test_parcours` : 1 victoire X, 1 victoire O, 1 nul |
| T33 | Quitter | RÉUSSI | `test_parcours` : message d'au revoir, code de sortie 0 |
| T40 | Compilation sans avertissement | RÉUSSI | `gcc -Wall -Wextra -std=c99` sur les 6 fichiers .c : 0 avertissement, 0 erreur (relancé dans `test_parcours`) |
| T41 | 50 parties consécutives | RÉUSSI | `test_parcours` : 50 parties enchaînées dans le même programme (25 victoires X, 25 nuls) ; `test_partie` : 300 parties au niveau facile |
| T42 | Saisie de plus de 100 caractères | RÉUSSI | `test_interface` (150 caractères) et `test_parcours` (300 caractères au menu et en jeu) |

## Exigences obligatoires du cahier (section 6)

| Exigence | Statut | Vérifiée par |
|---|---|---|
| EF-01 menu à 4 options | RÉUSSI | `test_parcours` |
| EF-02 saisie invalide au menu | RÉUSSI | T30 |
| EF-03 rejouer ou revenir au menu après chaque partie | RÉUSSI | `test_parcours` (T31, réponse invalide refusée) |
| EF-04 règles et numérotation des cases | RÉUSSI | `test_parcours` |
| EF-10, EF-11 grille 3×3 numérotée, réaffichée après chaque coup | RÉUSSI | T05 et `test_parcours` (la grille avec le X apparaît après le coup du joueur) |
| EF-12 l'humain joue X, l'ordinateur joue O | RÉUSSI | `test_parcours` (même quand l'ordinateur commence : il joue O) |
| EF-20 à EF-23 saisie, intervalle, case occupée, texte | RÉUSSI | T01 à T04, T42 |
| EF-30, EF-31 victoire et match nul | RÉUSSI | T10 à T15 |
| EF-32 résultat annoncé | RÉUSSI | `test_parcours` (à deux : « Victoire de X ! », « Victoire de O ! », « Match nul ! » ; contre l'ordinateur : « Victoire de O ! ») |
| EF-33 chacun son tour | RÉUSSI | parties scriptées de `test_parcours` et `test_partie` |
| EF-40 expert : l'ordinateur ne perd jamais | RÉUSSI | T23-auto, T24 |
| EF-41 facile : coup au hasard | RÉUSSI | T27 |
| EF-42, EF-43 choix du niveau et du premier joueur | RÉUSSI | `test_parcours` (valeurs invalides refusées, tirage au sort annoncé). Le fait que « hasard » donne bien l'un ou l'autre n'est pas mesuré statistiquement |
| EF-44 positions explorées affichées (expert) | RÉUSSI | `test_parcours` : « L'ordinateur joue en 1. Positions explorees : 55504 » ; non affiché au niveau facile |
| EF-45 (souhaitable) premier coup trouvé en cas d'égalité, documenté | RÉUSSI | comportement déterministe (T25 reproductible) ; documenté dans `ia.c` et dans le README |
| EF-50, EF-51 score cumulé affiché à chaque fin de partie | RÉUSSI | T32, `test_parcours` |
| EF-46 (facultatif) mode explication, EF-52 (facultatif) score dans `score.txt` | Non implémentés | pas de test (exigences facultatives) |

Les couleurs ANSI (cahier 4.3, facultatif) sont émises par `interface.c` : X rouge, O bleu et séparateurs jaunes. Les tests automatisés retirent les codes ANSI avant de comparer le texte ; ils ne valident donc pas les couleurs visuellement.

## Vérifications complémentaires exécutées

| Vérification | Résultat |
|---|---|
| `make ia_vs_ia` depuis la racine (point de la revue) | compile sans avertissement, le test se lance et réussit |
| Commande de l'annexe A du cahier, sans Makefile (`gcc -Wall -Wextra -std=c99 -o morpion main.c interface.c regles.c ia.c menu.c partie.c`) | 0 avertissement, exécutable fonctionnel |
| Compilation avec `-O2 -Wall -Wextra` (point de la revue sur `ia.c`) | 0 avertissement (avant : 2 « may be used uninitialized ») |
| Dépendances de l'exécutable (`ldd`) | uniquement la bibliothèque C ; sources limitées à `stdio.h`, `stdlib.h`, `string.h`, `time.h` |
| 200 entrées aléatoires (100 d'octets quelconques, 100 de chiffres) sur le jeu | 0 plantage, 0 blocage |
| Tests C, `ia_vs_ia`, jeu complet et les 200 entrées aléatoires avec AddressSanitizer + UndefinedBehaviorSanitizer | 0 erreur détectée |
| 5 bogues volontaires dans une copie jetable (anti-diagonale oubliée, Max/Min inversés, note de victoire modifiée, « rejouer » supprimé, grille toujours pleine) | les 5 sont détectés (de 2 à 52 échecs chacun) et le contrôle de couverture signale les tests du plan concernés : les tests ne passent pas à vide |

## Corrections apportées après la revue

`partie_contre_ia()` a été découpée en fonctions courtes pour séparer le tour humain, le tour de l'ordinateur et l'enregistrement du résultat.
La fin des entrées (Ctrl+D) interrompt maintenant proprement une partie contre l'ordinateur : aucun coup n'est joué à la place du joueur
et aucun résultat artificiel n'est ajouté au score. Les tests de parcours couvrent cette situation.

## Points non vérifiés dans cet environnement

- **T23** : réalisé manuellement par l’équipe, non rejoué dans cet environnement automatisé ; la couverture du plan tient compte de cette validation déclarée.
- **Windows** : validation complémentaire effectuée avec MSYS2 UCRT64 (GCC 16.2.0) dans PowerShell intégré à VS Code. `make`, `make clean`, `make test` et le lancement de `morpion.exe` ont été exécutés avec succès. Les tests unitaires et de parcours ont réussi dans cet environnement : 81 tests unitaires et 62 vérifications de parcours, sans échec ; le test IA contre IA a également réussi. Les essais manuels ont couvert le menu, les règles, le mode expert, le tirage du premier joueur, les saisies invalides, le refus d’une case occupée, la victoire, le score, le retour au menu et la sortie. Le mode facile et le mode deux joueurs n’ont pas fait l’objet d’une validation manuelle complète documentée sous Windows.
- **Temps de réponse sur l'ordinateur de la salle informatique** (T26 n'a été mesuré que sur la machine de test).
- **Rendu visuel exact des couleurs** : les codes ANSI sont présents et les tests fonctionnels passent, mais l’apparence doit être confirmée sur le terminal utilisé pour la démonstration. **Présentation orale** : pas de test.

## Incidents pendant les tests

- Avec les fichiers fournis, la première exécution de la suite existante donnait 7 échecs : 6 dus à l'affichage en couleur (les tests comparaient
  du texte sans retirer les codes ANSI) et 1 dû à une attente de ma conception (« aucun score ajouté » à la fin des entrées), qui ne correspondait pas au
  comportement réel. Les tests ont été adaptés (codes ANSI retirés, attente remplacée par « la fonction se termine ») ; le programme n'a pas été modifié pour les faire passer.
- Aucun test n'a échoué sur la version finale.
