[arbre_decision.md](https://github.com/user-attachments/files/36580289/arbre_decision.md)
# Arbre de décision de Minimax

Document d'une page, prévu pour être utilisé au tableau. Les notes et les nombres de positions ci-dessous
sont contrôlés par `tests/ia_vs_ia.c` (test T25, voir `tests/rapport_tests.md`).

## 1. Les notes

L'ordinateur joue **O** (il maximise : « Max »), l'humain joue **X** (il minimise : « Min »).

| Fin de partie | Note pour l'ordinateur |
|---|---|
| L'ordinateur gagne | `10 - profondeur` |
| Match nul | `0` |
| L'humain gagne | `profondeur - 10` |

La profondeur compte les coups joués depuis le début de la recherche : une victoire rapide vaut plus,
une défaite tardive vaut moins qu'une défaite rapide.

## 2. Arbre complet de l'exemple 2.5 (il reste les cases 6 et 9, c'est à O de jouer)

X menace de gagner en 9 (diagonale 1-5-9). Que fait l'ordinateur ?

```
                      ┌──────────────────────────────────┐
                      │           O joue (MAX)           │
                      │            X | O | X             │
                      │            --+---+--             │
                      │            O | X | 6             │
                      │            --+---+--             │
                      │            O | X | 9             │
                      │      note = max(0 ; -9) = 0      │
                      └──────────────────────────────────┘
                  ┌─────────────────────┴─────────────────────┐
┌──────────────────────────────────┐        ┌──────────────────────────────────┐
│      O joue en 9  (CHOISI)       │        │      O joue en 6  (REJETE)       │
│            X | O | X             │        │            X | O | X             │
│            --+---+--             │        │            --+---+--             │
│            O | X | 6             │        │            O | X | O             │
│            --+---+--             │        │            --+---+--             │
│            O | X | O             │        │            O | X | 9             │
│    bloque la diagonale 1-5-9     │        │    X n'a plus qu'un coup : 9     │
└──────────────────────────────────┘        └──────────────────────────────────┘
                  │                                           │
                  ▼                                           ▼
┌──────────────────────────────────┐        ┌──────────────────────────────────┐
│           X joue en 6            │        │           X joue en 9            │
│            X | O | X             │        │            X | O | X             │
│            --+---+--             │        │            --+---+--             │
│            O | X | X             │        │            O | X | O             │
│            --+---+--             │        │            --+---+--             │
│            O | X | O             │        │            O | X | X             │
│ grille pleine, personne n'aligne │        │    X aligne 1-5-9 (diagonale)    │
└──────────────────────────────────┘        └──────────────────────────────────┘
         MATCH NUL : note 0                      X GAGNE : note -10 + 1 = -9
       (0 est meilleur que -9)                         (profondeur 1)
```

**Lecture de l'arbre :**

1. Si O joue en **6**, X joue en 9 et gagne (diagonale 1-5-9). On est à la profondeur 1, la note est −10 + 1 = **−9**.
2. Si O joue en **9**, il bloque la diagonale. X n'a plus que la case 6, la grille est pleine, personne n'aligne : note **0**.
3. O est « Max » : il compare **0** et **−9**, il choisit **0**, donc la **case 9**.

Contrôle avec le programme : `minimax()` renvoie −9 pour la case 6 et 0 pour la case 9, `meilleur_coup()` renvoie 9, et
**4 positions** sont explorées au total (le test T25 le vérifie à chaque `make test`).

## 3. L'algorithme (correspond à `ia.c`)

```
minimax(grille, profondeur, est_max):
    si l'ordinateur a gagné : retourner 10 - profondeur
    si l'humain a gagné     : retourner profondeur - 10
    si la grille est pleine : retourner 0
    pour chaque case libre :
        jouer le symbole de l'ordinateur (si est_max) ou de l'humain (sinon)
        valeur = minimax(grille, profondeur + 1, non est_max)
        annuler le coup
        si est_max : garder la plus grande valeur ; sinon : garder la plus petite
    retourner la valeur gardée

meilleur_coup(grille):
    pour chaque case libre (de 1 à 9) :
        jouer le coup de l'ordinateur ; score = minimax(grille, 0, faux) ; annuler le coup
        si score > meilleur_score : on retient cette case (la première trouvée en cas d'égalité)
    retourner la case retenue
```

Dans le code, la fonction `evaluer_coup()` joue le coup, appelle `minimax()` et annule le coup. Une variable `premier`
sert à initialiser la meilleure note avec la première valeur rencontrée, à la place de l'infini du pseudo-code.

## 4. Combien de positions ?

Chaque appel à `minimax()` compte pour une position (compteur `positions_explorees()`).

| Situation (l'ordinateur joue O) | Positions explorées | Coup choisi | Note |
|---|---|---|---|
| Grille vide, l'ordinateur commence | 549 945 | case 1 | 0 |
| X a joué au centre (case 5) | 55 504 | case 1 | 0 |
| X a joué dans un coin (case 1) | 59 704 | case 5 | 0 |
| Exemple ci-dessus (2 cases libres) | 4 | case 9 | 0 (la case 6 vaut −9) |

Ces valeurs sont exactement celles du cahier des charges (section 8.5). Le programme explore tout l'arbre :
il n'y a pas d'élagage alpha-bêta, c'est une amélioration facultative non réalisée.

## 5. À retenir

- Deux joueurs parfaits font toujours match nul au morpion : si l'humain joue parfaitement, c'est nul ; s'il se trompe, l'ordinateur en profite.
- Quatre pièges à éviter : oublier d'annuler le coup après l'appel récursif, oublier le cas de base, confondre Max et Min,
  mal placer le compteur (il doit être incrémenté à chaque entrée dans `minimax()`).
