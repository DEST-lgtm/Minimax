#include "regles.h"

/* Verifie si un joueur a aligne trois symboles sur une ligne, colonne ou diagonale. */
int a_gagne(char grille[TAILLE][TAILLE], char joueur)
{
    int i;

    if (joueur != JOUEUR_X && joueur != JOUEUR_O)
        return 0;

    /* Verification des lignes et des colonnes. */
    for (i = 0; i < TAILLE; i++)
    {
        if (grille[i][0] == joueur &&
            grille[i][1] == joueur &&
            grille[i][2] == joueur)
            return 1;

        if (grille[0][i] == joueur &&
            grille[1][i] == joueur &&
            grille[2][i] == joueur)
            return 1;
    }

    /* Verification des deux diagonales. */
    if (grille[0][0] == joueur &&
        grille[1][1] == joueur &&
        grille[2][2] == joueur)
        return 1;

    if (grille[0][2] == joueur &&
        grille[1][1] == joueur &&
        grille[2][0] == joueur)
        return 1;

    return 0;
}

/* Indique si aucune case vide ne reste sur la grille. */
int grille_pleine(char grille[TAILLE][TAILLE])
{
    int i;
    int j;

    for (i = 0; i < TAILLE; i++)
    {
        for (j = 0; j < TAILLE; j++)
        {
            if (grille[i][j] == VIDE)
                return 0;
        }
    }

    return 1;
}

/* Determine le resultat de la partie en donnant la priorite a une victoire. */
EtatPartie etat_partie(char grille[TAILLE][TAILLE])
{
    if (a_gagne(grille, JOUEUR_X))
        return VICTOIRE_X;

    if (a_gagne(grille, JOUEUR_O))
        return VICTOIRE_O;

    if (grille_pleine(grille))
        return MATCH_NUL;

    return EN_COURS;
}
