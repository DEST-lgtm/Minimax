# Support de présentation – Morpion Minimax (version texte)

Le support projetable est `support_presentation.pptx` (11 diapositives, notes d'orateur dans chaque diapositive).
Le fichier `support_presentation.pdf` est la même présentation en PDF et sert de secours.
Ce fichier-ci en est la version texte, avec le déroulé de 10 minutes (7 intervenants).
Les chiffres viennent des exécutions réelles décrites dans le rapport de tests.

| N° | Diapositive | Intervenant | Temps |
|---|---|---|---|
| 1 | Morpion invincible (titre, équipe, 2026 – 2027) | Alao | 0:00 – 0:45 |
| 2 | Essayez de battre la machine ! (défi, capture du programme) | Fawaz AMOUSSA | 0:45 – 2:45 |
| 3 | Plus qu'une IA : un jeu complet (modes, règles, score) | Rosol | 2:45 – 3:30 |
| 4 | 8 façons de gagner | Rayane | 3:30 – 4:15 |
| 5 | Minimax donne une note à chaque fin de partie | Joanes | 4:15 – 5:00 |
| 6 | Minimax pas à pas (cases 6 et 9) | Joanes | 5:00 – 5:40 |
| 7 | L'arbre de décision : l'ordinateur joue O | Joanes | 5:40 – 6:30 |
| 8 | Minimax dans le code | Alao | 6:30 – 7:45 |
| 9 | Comment le code est organisé | Destil | 7:45 – 8:30 |
| 10 | Conclusion : les tests le prouvent | Moïse | 8:30 – 9:20 |
| 11 | L'équipe : qui a fait quoi | Alao | 9:20 – 10:00 |

## Contenu et notes de chaque diapositive

### 1. Morpion invincible (titre, équipe, 2026 – 2027)

Intervenant : Alao — 0:00 à 0:45.  
Accueil des lycéens. Présenter l'équipe (7 étudiants), le cours préparatoire (INGE 1 puis INGE 2, puis les écoles partenaires) et le projet en deux phrases :  
« En deux semaines, à sept, nous avons programmé en C un morpion contre lequel il est impossible de gagner. L'ordinateur utilise l'algorithme Minimax. »  
Annoncer le fil rouge : « Essayez de battre la machine, puis nous vous montrons pourquoi vous n'y arriverez pas. »

### 2. Essayez de battre la machine ! (défi, capture du programme)

Intervenant : Fawaz AMOUSSA — 0:45 à 2:45.  
DÉFI : deux ou trois lycéens viennent jouer contre l'ordinateur en niveau expert. Lancer le programme (./morpion), choisir 1 (jouer contre l'ordinateur), niveau 2 (expert), « Qui commence ? » 1 (le lycéen).  
Consigne : taper un numéro de case de 1 à 9. Laisser le lycéen essayer de gagner. Montrer, après chaque coup de l'ordinateur, la ligne « Positions explorées » : l'ordinateur étudie des milliers de positions.  
Si un lycéen tape n'importe quoi (lettre, 0, 10, case déjà prise), le programme refuse et redemande : à signaler, Destil l'expliquera avec l'organisation du code.  
Résultat attendu : match nul au mieux, l'ordinateur gagne si le lycéen se trompe. Ne jamais dire « c'est truqué » : l'ordinateur calcule.  
Matériel : ordinateur avec le programme compilé, vidéoprojecteur, copie de secours sur clé USB.  
La capture à l'écran est la sortie réelle du programme, avec la frappe du joueur (5) ajoutée.

### 3. Plus qu'une IA : un jeu complet (modes, règles, score)

Intervenant : Rosol — 2:45 à 3:30.  
Le menu propose : jouer contre l'ordinateur, à deux, lire les règles ou quitter. Contre l'ordinateur, on choisit le niveau et qui commence (vous, l'ordinateur ou le hasard).  
Niveau facile = case libre au hasard (fonction coup_aleatoire, dans partie.c) ; niveau expert = Minimax.  
Le score cumulé s'affiche après chaque partie, puis le programme propose de rejouer ou de revenir au menu. Le joueur humain joue X, l'ordinateur joue O.

### 4. 8 façons de gagner

Intervenant : Rayane — 3:30 à 4:15.  
Comment le programme sait qui a gagné : il y a exactement 8 façons de gagner au morpion, 3 lignes (1-2-3, 4-5-6, 7-8-9), 3 colonnes (1-4-7, 2-5-8, 3-6-9) et 2 diagonales (1-5-9, 3-5-7). Les cases surlignées montrent chaque alignement.  
a_gagne() vérifie si un joueur a aligné trois symboles. grille_pleine() vérifie qu'il ne reste aucune case libre. etat_partie() répond : en cours, victoire de X, victoire de O ou match nul.  
Point à souligner : on teste la victoire avant la grille pleine, pour qu'une victoire au 9e coup ne soit pas prise pour un match nul.

### 5. Minimax donne une note à chaque fin de partie

Intervenant : Joanes — 4:15 à 5:00.  
Pour comparer des situations, l'ordinateur leur donne une note du point de vue de l'ordinateur :  
- il gagne : 10 moins la profondeur (la profondeur = nombre de coups joués depuis le début de la recherche) : une victoire rapide vaut plus ;  
- match nul : 0 ;  
- l'humain gagne : profondeur moins 10 : négatif, et moins grave si la défaite arrive tard.  
Deux rôles alternent : l'ordinateur est « Max » (il prend la meilleure note), l'humain est « Min » (on suppose qu'il joue le coup le plus mauvais pour l'ordinateur). D'où le nom Mini-Max.  
Enchaîner : « Voyons un exemple, pas à pas. »

### 6. Minimax pas à pas (cases 6 et 9)

Intervenant : Joanes — 5:00 à 5:40.  
Il reste les cases 6 et 9, c'est à l'ordinateur (O) de jouer.  
1. Il essaie la case 6 : X répond en 9 et gagne, note −9.  
2. Il essaie la case 9 : X joue en 6, la grille est pleine, note 0.  
3. Il garde le maximum : max(−9 ; 0) = 0, donc O joue en 9 et bloque X.

### 7. L'arbre de décision : l'ordinateur joue O

Intervenant : Joanes — 5:40 à 6:30.  
Situation : X O X / O X _ / O X _, il reste les cases 6 et 9, c'est à l'ordinateur (O) de jouer. X menace de gagner en 9 (diagonale 1-5-9).  
Branche du bas (O en 6) : si O joue en 6, X joue en 9 et aligne 1-5-9 (cases surlignées). On est à la profondeur 1, la note est −10 + 1 = −9.  
Branche du haut (O en 9) : si O joue en 9, il bloque la diagonale. X n'a plus que la case 6, la grille est pleine, personne n'aligne : match nul, note 0.  
L'ordinateur est « Max » : il compare 0 et −9, il choisit 0, donc la case 9 (flèche verte épaisse).  
Ces notes (0 et −9) et le nombre de positions de cet exemple (4) sont contrôlés par le test T25 du programme.  
Lycéens : « Et si on faisait cela à chaque coup, avec beaucoup plus de branches ? » → c'est tout l'algorithme (récursivité), voir la diapositive suivante.

### 8. Minimax dans le code

Intervenant : Alao — 6:30 à 7:45.  
Montrer la fonction minimax() dans l'éditeur (ia.c). Elle est récursive : elle s'appelle elle-même sur la position suivante et s'arrête quand la partie est finie (victoire, défaite ou grille pleine) : c'est le cas de base.  
Pour chaque case libre : on joue, on demande la note de la position suivante, puis on annule le coup. L'ordinateur (MAX) garde la plus grande note, l'humain (MIN) la plus petite.  
Le compteur de positions est incrémenté à chaque entrée dans minimax() : 549 945 positions pour le premier coup sur une grille vide. Après un X au centre, le programme annonce 55 504 positions (affiché à l'écran pendant la démonstration).  
Temps de réponse : moins d'1 seconde.  
Pas d'élagage alpha-bêta : on explore tout l'arbre (amélioration facultative non réalisée). Aux échecs il y a trop de positions : on ajoute l'élagage et des méthodes d'évaluation.

### 9. Comment le code est organisé

Intervenant : Destil — 7:45 à 8:30.  
Le programme est découpé en modules : main.c lance menu.c et partie.c ; partie.c utilise regles.c, interface.c et ia.c. Les constantes communes sont dans morpion.h.  
Interface et saisie : la saisie est lue comme du texte (fgets), puis convertie. Une lettre, un nombre hors de 1 à 9, une case occupée ou 300 caractères sont refusés avec un message clair, et le programme redemande. Faire taper « abc » ou « 10 » par un lycéen.

### 10. Conclusion : les tests le prouvent

Intervenant : Moïse — 8:30 à 9:20.  
Les chiffres viennent de l'exécution réelle de « make test » (rapport de tests) : 153 vérifications automatiques réussies, 0 échec.  
26 tests du plan sur 26 réussis : 25 vérifiés automatiquement, et T23 (20 parties humaines) réalisé à la main par Alao : 12 nuls, 8 victoires de l'ordinateur.  
0 défaite sur 1 284 parties contre tous les adversaires possibles. 10 parties IA contre IA toutes nulles. 0 plantage sur 200 entrées aléatoires. Compilation sans avertissement. Testé aussi sous Windows 11.

### 11. L'équipe : qui a fait quoi

Intervenant : Alao — 9:20 à 10:00.  
Montrer l'équipe en entier. Conclure : c'est une IA de recherche programmée de zéro, qui calcule et n'apprend pas. Parcours : INGE 1, INGE 2, écoles partenaires, puis Python. Remercier l'équipe et les lycéens.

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
