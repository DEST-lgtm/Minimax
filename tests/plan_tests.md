[plan_tests.md](https://github.com/user-attachments/files/36580201/plan_tests.md)

# Plan de tests – Morpion Minimax

Ce document décrit **ce qui est prévu** : les tests de la section 12 du cahier des charges, avec le programme qui les
exécute. Les résultats obtenus sont consignés dans `tests/rapport_tests.md`.

## Lancer les tests

```sh
make              # à la racine : compile le jeu
make ia_vs_ia     # compile et lance seulement le test IA contre IA
make test         # compile et lance tous les tests (nécessite bash et gcc)
```

`make test` se termine par un contrôle de couverture (`couverture_plan.sh`) : pour chaque test T01 à T42 de ce plan,
il vérifie que le journal contient au moins une vérification réussie portant cet identifiant et aucun échec.
Un test du plan qui n'a pas été exécuté, ou qui échoue, fait donc échouer `make test`.

Les tests sont dans `tests/` :

| Fichier | Rôle |
|---|---|
| `test_regles.c` | tests des règles (T10 à T15) et de `nombre_cases_libres` |
| `test_interface.c` | tests de l'interface : cases, saisie clavier simulée (T01 à T04, T42) |
| `test_ia.c` | tests de l'IA : victoire, blocage, double menace, valeurs de référence, temps (T20 à T22, T25, T26) |
| `test_partie.c` | tests du déroulé des parties et du score (T27, T32, T41) |
| `ia_vs_ia.c` | test IA contre IA, vérification exhaustive que l'IA ne perd jamais et valeurs de référence du compteur (T23-auto, T24, T25) |
| `couverture_plan.sh` | vérifie que chaque test du plan a été exécuté et réussi |
| `test_parcours.sh` | lance le vrai programme avec des saisies simulées (T05, T27, T30 à T33, T40 à T42, robustesse, exigences EF) |
| `test_util.h` | petit outil commun aux tests (affichage OK / ÉCHEC, saisie simulée) |

Les symboles du jeu sont affichés en couleur (codes ANSI) : `test_parcours.sh` retire ces codes avant de comparer le texte.
| `Makefile` | compile et enchaîne les tests |

Chaque ligne de résultat des tests commence par l'identifiant du cahier (ex. « T22 IA (O) cree la double menace en 9 »).

## 12.1 Interface

| N° | Test | Entrée | Résultat attendu | Exécuté par |
|---|---|---|---|---|
| T01 | Case valide | `5` | Le symbole est placé au centre | `test_interface.c` |
| T02 | Hors intervalle | `0`, `10`, `-3` | Message d'erreur, nouvelle saisie | `test_interface.c` |
| T03 | Case occupée | une case déjà jouée | Message d'erreur, nouvelle saisie | `test_interface.c` |
| T04 | Saisie non numérique | `abc`, `#`, Entrée seule | Aucun plantage, nouvelle saisie | `test_interface.c` |
| T05 | Grille vide | début de partie | Les chiffres 1 à 9 sont visibles et alignés | `test_parcours.sh` |

## 12.2 Règles

| N° | Test | Résultat attendu | Exécuté par |
|---|---|---|---|
| T10 | Victoire sur chacune des 3 lignes (X et O) | `a_gagne()` renvoie 1 | `test_regles.c` |
| T11 | Victoire sur chacune des 3 colonnes (X et O) | `a_gagne()` renvoie 1 | `test_regles.c` |
| T12 | Victoire sur chacune des 2 diagonales (X et O) | `a_gagne()` renvoie 1 | `test_regles.c` |
| T13 | Grille pleine sans vainqueur | `etat_partie()` renvoie `MATCH_NUL` | `test_regles.c` |
| T14 | Grille en cours | `etat_partie()` renvoie `EN_COURS` | `test_regles.c` |
| T15 | Victoire sur le 9e coup | victoire annoncée, et non match nul | `test_regles.c` |

## 12.3 Intelligence artificielle

| N° | Test | Résultat attendu | Exécuté par |
|---|---|---|---|
| T20 | L'ordinateur peut gagner en un coup | il joue le coup gagnant | `test_ia.c` |
| T21 | L'humain menace de gagner en un coup | l'ordinateur bloque | `test_ia.c` |
| T22 | L'ordinateur peut créer une double menace | il la crée | `test_ia.c` |
| T23 | Un humain joue 20 parties en essayant de gagner | l'ordinateur ne perd aucune partie | **voir note 1** (T23-auto : `ia_vs_ia.c`) |
| T24 | IA contre IA sur toutes les ouvertures possibles | toutes les parties finissent par un match nul | `ia_vs_ia.c` (**voir note 2**) |
| T25 | Valeurs de référence du compteur (section 8.5) | 549 945 (grille vide), 55 504 (X au centre), 59 704 (X dans un coin), 4 (exemple 2.5), avec le coup et la note | `ia_vs_ia.c`, `test_ia.c`, `test_parcours.sh` |
| T26 | Temps de réponse | inférieur à 1 seconde | `test_ia.c` |
| T27 | Niveau facile | les coups varient d'une partie à l'autre | `test_partie.c`, `test_parcours.sh` |

**Note 1 – T23.** Ce test demande qu'une vraie personne joue 20 parties contre l'IA en essayant de gagner.
L'équipe confirme que ces 20 parties ont été réalisées conformément à la consigne et que l'IA n'a perdu aucune partie.
La validation humaine est signalée dans `tests/rapport_tests.md`. En complément, `ia_vs_ia.c` explore
automatiquement toutes les réponses possibles de l'adversaire (T23-auto), ce qui apporte une vérification exhaustive
indépendante du test humain.

**Note 2 – T24.** On interprète « toutes les ouvertures possibles » comme : le premier joueur est forcé de jouer chacune
des 9 cases en premier coup, puis les deux IA jouent seules. On ajoute une partie où l'IA choisit son ouverture elle-même.
Une ouverture forcée suivie d'un coup de la seconde IA forcé aussi ne donnerait pas forcément un nul (ce serait un coup
imposé volontairement mauvais), donc on ne l'a pas retenue.

## 12.4 Menu, score et robustesse

| N° | Test | Résultat attendu | Exécuté par |
|---|---|---|---|
| T30 | Choix de menu invalide | message d'erreur, menu réaffiché | `test_parcours.sh` |
| T31 | Rejouer après une partie | une nouvelle grille vide est créée | `test_parcours.sh` |
| T32 | Score après 3 parties | les trois compteurs sont corrects | `test_partie.c`, `test_parcours.sh` |
| T33 | Quitter le programme | fermeture propre | `test_parcours.sh` |
| T40 | Compilation avec `-Wall -Wextra` | zéro avertissement | `test_parcours.sh` |
| T41 | 50 parties consécutives | aucun plantage | `test_parcours.sh` (+ 300 parties dans `test_partie.c`) |
| T42 | Saisie de plus de 100 caractères | aucun plantage | `test_interface.c`, `test_parcours.sh` |

## Tests complémentaires (hors numérotation du cahier)

Ils vérifient des exigences obligatoires qui n'ont pas de numéro T dans la section 12.

| Sujet | Exigence | Exécuté par |
|---|---|---|
| Menu : 4 options affichées | EF-01 | `test_parcours.sh` |
| Règles affichées avec la numérotation 1 à 9 | EF-04 | `test_parcours.sh` |
| Après chaque partie : rejouer ou revenir au menu | EF-03 | `test_parcours.sh` |
| L'humain joue X, l'ordinateur joue O | EF-12 | `test_parcours.sh` |
| Résultat annoncé (victoire de X, de O, match nul) | EF-32 | `test_parcours.sh` |
| Choix du niveau et du premier joueur, saisies invalides refusées | EF-42, EF-43 | `test_parcours.sh` |
| Positions explorées affichées après chaque coup expert | EF-44 | `test_parcours.sh` |
| Score cumulé et affiché à chaque fin de partie | EF-50, EF-51 | `test_partie.c`, `test_parcours.sh` |
| `nombre_cases_libres()` | prototype imposé §7.4 | `test_regles.c` |
| Fin des entrées (Ctrl+D) sans boucle infinie | robustesse | `test_interface.c`, `test_parcours.sh` |
| 200 entrées aléatoires (octets quelconques, puis chiffres) : aucun plantage ni blocage | objectif technique §3.3 | `test_parcours.sh` |

## Ce que ce plan ne couvre pas

- Aucun test sous Windows (pas de poste Windows à disposition au moment de l'écriture du plan).
- L'aspect visuel de la grille n'est vérifié que par comparaison de texte (lignes identiques, même largeur).
- Les exigences facultatives EF-46 (mode explication) et EF-52 (score dans un fichier) ne sont pas implémentées, donc pas testées.
