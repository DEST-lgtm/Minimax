# Arbre de décision – Algorithme Minimax

Ce document présente le fonctionnement de Minimax tel qu’il est implémenté dans `ia.c`.

## Principe général (dans notre code)

La fonction `minimax` explore récursivement toutes les cases libres :

- Si c’est le tour de l’IA (`est_max == 1`), elle maximise le score.
- Si c’est le tour de l’humain (`est_max == 0`), on suppose qu’il minimise le score.

Évaluation des positions terminales (dans `minimax`) :

| Situation              | Score renvoyé          |
|------------------------|------------------------|
| L’IA a gagné           | `10 - profondeur`      |
| L’humain a gagné       | `profondeur - 10`      |
| Match nul              | `0`                    |

La profondeur favorise les victoires rapides et pénalise moins les défaites lointaines.

La fonction `meilleur_coup` essaie chaque case libre, appelle `minimax` avec `est_max = 0` (c’est ensuite à l’adversaire de jouer), et retient le coup qui donne le meilleur score.

---

## Exemple concret (grille simple)

On prend une situation en milieu de partie pour que l’arbre reste lisible.

**État initial de la grille :**

```
 X | O | X
---+---+---
 O |   |  
---+---+---
   |   |  
```

Cases libres : 5, 6, 7, 8, 9.  
C’est au tour de l’IA (symbole `O`).

### Étape 1 – Coups possibles pour l’IA

L’IA teste chaque case libre :

- Case 5 → score évalué par Minimax
- Case 6 → score évalué par Minimax
- Case 7 → score évalué par Minimax
- Case 8 → score évalué par Minimax
- Case 9 → score évalué par Minimax

### Étape 2 – Exploration (schéma simplifié pour la case 5)

```
Position de départ
        |
        +-- IA joue case 5
                |
                +-- Humain joue case 6 → évaluation récursive
                +-- Humain joue case 7 → évaluation récursive
                +-- Humain joue case 8 → évaluation récursive
                +-- Humain joue case 9 → évaluation récursive
```

À chaque feuille (partie terminée) on calcule le score selon la formule ci-dessus, puis on remonte :

- Nœud MAX (IA) : on garde le score le plus élevé
- Nœud MIN (humain) : on garde le score le plus bas

### Étape 3 – Propagation des scores

Les scores remontent jusqu’à la racine.  
`meilleur_coup` compare les scores obtenus pour chaque premier coup possible et sélectionne celui qui maximise le résultat.

### Étape 4 – Décision finale

L’IA choisit la case qui lui donne le meilleur score (en cas d’égalité, la première trouvée dans l’ordre de parcours des cases).

---

## Correspondance avec le code

- `minimax(grille, profondeur, est_max, ia, humain)`  
  → exploration récursive + évaluation

- `meilleur_coup(grille, ia, humain)`  
  → boucle sur les cases libres, appel à `minimax`, sélection du meilleur coup

- Compteur de positions explorées : `positions_explorees()` / `reinitialiser_compteur()`

Sur une grille vide, Minimax explore plusieurs centaines de milliers de positions (ordre de grandeur : ~550 000), ce qui reste très rapide en 3×3.
