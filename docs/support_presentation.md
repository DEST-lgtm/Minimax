# Support de présentation – Morpion Minimax (version texte)

Le support projetable est `support_presentation.pptx` (7 diapositives, texte de 18 pt minimum, notes d'orateur dans chaque diapositive).
Le fichier `support_presentation.pdf` est la même présentation en PDF : il s'affiche à l'identique sur tous les logiciels et sert de secours.
Ce fichier-ci en est la version texte, avec le déroulé de 10 minutes de la section 14 du cahier des charges (7 intervenants).
Les chiffres viennent des exécutions réelles décrites dans le rapport de tests.

| N° | Diapositive | Intervenant | Durée |
|---|---|---|---|
| 1 | Morpion invincible (titre, équipe, 2026 – 2027) | Alao | 0 – 1 min |
| 2 | Essayez de battre la machine ! (défi des lycéens, capture du programme) | Fawaz AMOUSSA | 1 – 3 min |
| 3 | 8 façons de gagner (`a_gagne`, `grille_pleine`, `etat_partie`) | Rayane | 3 – 4 min |
| 4 | Minimax donne une note à chaque fin de partie | Joanes | 4 – 6 min |
| 5 | L'arbre de décision (exemple 2.5, grilles X/O, notes 0 et −9) | Joanes | 4 – 6 min |
| 6 | Minimax dans le code (549 945 positions, moins de 100 ms) | Alao | 6 – 8 min |
| 7 | Conclusion : les tests le prouvent, l'équipe et les rôles | Destil, Rosol, Moïse puis Alao | 8 – 10 min |

Sur la diapositive 7, les quatre derniers intervenants parlent 30 secondes chacun : Destil de 8 min à 8 min 30, Rosol de 8 min 30 à 9 min, Moïse de 9 min à 9 min 30, Alao de 9 min 30 à 10 min.
Alao parle donc trois fois (diapositives 1, 6 et 7) ; Fawaz AMOUSSA, Rayane et Joanes une fois chacun.

## Contenu de chaque diapositive

1. **Morpion invincible.** Projet INGE 1 · INGE 2, 2026 – 2027, les sept membres de l'équipe. Fil rouge : « Essayez de battre la machine ».
2. **Le défi.** Capture de la sortie réelle du programme (grille avec un X au centre, « L'ordinateur joue en 1. Positions explorees : 55504 »).
   Trois étapes : taper une case de 1 à 9, l'ordinateur répond, au mieux un match nul. Démonstration en direct avec deux ou trois lycéens.
3. **8 façons de gagner.** Les 8 alignements dessinés (3 lignes, 3 colonnes, 2 diagonales) ; sans alignement et 9 cases remplies : match nul.
4. **Les notes.** `10 − profondeur` (l'ordinateur gagne), `0` (nul), `profondeur − 10` (l'humain gagne) ; l'ordinateur est MAX, l'humain est MIN.
5. **L'arbre.** Il reste les cases 6 et 9 : si O joue en 6, X gagne en 9 (note −9) ; si O joue en 9, match nul (note 0) ; O choisit 0, donc la case 9.
   Ces valeurs (0, −9 et les 4 positions explorées) sont vérifiées par le test T25. L'arbre est dessiné en une seule image, pour qu'il s'affiche pareil dans tous les logiciels.
6. **Le code.** `minimax()` est récursive avec un cas de base ; le compteur donne 549 945 positions pour le premier coup ; temps de réponse inférieur à 1 seconde
   (mesures observées : environ 55 ms sous Linux et 143 ms sous Windows ; les temps dépendent de la machine).
7. **Conclusion.** Chiffres des tests : 152 vérifications automatiques réussies, 0 défaite de l'ordinateur sur 1 284 parties contre tous les adversaires possibles,
   10 parties IA contre IA toutes nulles, 0 plantage sur 200 entrées aléatoires, 0 avertissement de compilation.
   Les sept membres et leur rôle : Alao AMOUSSA (chef de projet, IA Minimax, `main.c`, Makefile), TOUMOUDAGOU Joanes (analyse de l'IA, arbre de décision, test IA contre IA),
   Fawaz AMOUSSA (déroulé des parties, niveau facile), Destil AGUEDJO (interface du jeu), KLIKPEZO Rosol (menu, choix de jeu et score),
   SATCHIVI Moïse (tests, documentation, présentation), Rayane BADAROU (règles du jeu).
   À dire par Moïse (non affiché sur la diapositive) : le test T23 (20 parties humaines) est déclaré réalisé par l’équipe et n’est pas un résultat de `make test`. Le jeu et la suite de tests ont également été compilés et exécutés sous Windows avec MSYS2 UCRT64 et PowerShell intégré à VS Code.
   À dire par Alao pour conclure (non affiché) : IA de recherche qui calcule et n'apprend pas ; aux échecs, élagage et évaluation en plus ; parcours INGE 1, INGE 2, écoles partenaires, puis Python.
   À dire par Destil : la saisie est lue comme du texte (`fgets`) ; une lettre, un nombre hors de 1 à 9, une case occupée ou 300 caractères sont refusés avec un message clair, et le programme redemande.
   À dire par Rosol : niveau facile = case libre au hasard (fonction `coup_aleatoire`, dans `partie.c`, pas dans `ia.c`) ; niveau expert = Minimax ; score cumulé, puis « rejouer » ou retour au menu.

## Questions probables des lycéens

| Question | Réponse à préparer |
|---|---|
| L'ordinateur triche-t-il ? | Non. Il étudie toutes les possibilités avant de jouer, puis choisit la meilleure. |
| Pourquoi ne peut-on pas gagner ? | Au morpion, un joueur parfait contre un joueur parfait fait toujours match nul. |
| Est-ce de la vraie IA ? | C'est une IA de recherche et de décision, à la base des programmes d'échecs. Elle n'apprend pas seule : elle calcule. |
| Et pour les échecs ? | Il y a beaucoup trop de positions : on utilise l'élagage et des méthodes d'évaluation en plus de Minimax. |
| Pourquoi le langage C ? | Pour comprendre le fonctionnement interne d'une IA. En Python, on utilisera ensuite des bibliothèques toutes prêtes. |
| Combien de temps pour le faire ? | Deux semaines, à sept, avec un travail réparti en modules. |

## Matériel

Un ordinateur avec le programme compilé, un vidéoprojecteur ou un grand écran, un tableau ou une affiche, une copie imprimée de `arbre_decision.md`, une clé USB de secours.

## Remarques

- La capture de la diapositive 2 a été composée à partir de la sortie réelle du programme : la frappe du joueur (5) y est ajoutée, comme l'afficherait un terminal.
- Document à relire et à adapter par les responsables du support avant utilisation.
