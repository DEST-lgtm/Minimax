#include "ia.h"
#include "regles.h"

static long compteur_positions = 0;

int minimax(char grille[TAILLE][TAILLE], int profondeur, int est_max, char ia, char humain)
{
    int meilleur_score;
    int premier = 1;
    int score;

    compteur_positions++;

    if (a_gagne(grille, ia))
        return 10 - profondeur;

    if (a_gagne(grille, humain))
        return profondeur - 10;

    if (grille_pleine(grille))
        return 0;

    if (est_max)
    {
        for (int i = 0; i < TAILLE; i++)
        {
            for (int j = 0; j < TAILLE; j++)
            {
                if (grille[i][j] == VIDE)
                {
                    grille[i][j] = ia;
                    score = minimax(grille, profondeur + 1, 0, ia, humain);
                    grille[i][j] = VIDE;

                    if (premier || score > meilleur_score)
                    {
                        meilleur_score = score;
                        premier = 0;
                    }
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < TAILLE; i++)
        {
            for (int j = 0; j < TAILLE; j++)
            {
                if (grille[i][j] == VIDE)
                {
                    grille[i][j] = humain;
                    score = minimax(grille, profondeur + 1, 1, ia, humain);
                    grille[i][j] = VIDE;

                    if (premier || score < meilleur_score)
                    {
                        meilleur_score = score;
                        premier = 0;
                    }
                }
            }
        }
    }

    return meilleur_score;
}

int meilleur_coup(char grille[TAILLE][TAILLE], char ia, char humain)
{
    int meilleur_score;
    int meilleur_case = -1;
    int premier = 1;
    int score;

    for (int i = 0; i < TAILLE; i++)
    {
        for (int j = 0; j < TAILLE; j++)
        {
            if (grille[i][j] == VIDE)
            {
                grille[i][j] = ia;
                score = minimax(grille, 0, 0, ia, humain);
                grille[i][j] = VIDE;

                if (premier || score > meilleur_score)
                {
                    meilleur_score = score;
                    meilleur_case = i * TAILLE + j + 1;
                    premier = 0;
                }
            }
        }
    }

    return meilleur_case;
}

long positions_explorees(void)
{
    return compteur_positions;
}

void reinitialiser_compteur(void)
{
    compteur_positions = 0;
}
