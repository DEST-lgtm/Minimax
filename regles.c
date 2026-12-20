#include "regles.h"

/*
 * Fonction : ligne_ou_colonne_gagnante
 * Role : verifie si la ligne et la colonne d'indice donne sont remplies par le joueur
 * Parametres :
 *   grille : la grille de jeu
 *   joueur : le symbole teste
 *   indice : numero de ligne et de colonne a tester (0 a 2)
 * Retour : 1 si la ligne ou la colonne est gagnante, 0 sinon
 */
static int ligne_ou_colonne_gagnante(char grille[TAILLE][TAILLE],
                                     char joueur, int indice)
{
    int position;
    int ligne_complete = 1;
    int colonne_complete = 1;

    for (position = 0; position < TAILLE; position++) {
        if (grille[indice][position] != joueur)
            ligne_complete = 0;
        if (grille[position][indice] != joueur)
            colonne_complete = 0;
    }
    return ligne_complete || colonne_complete;
}

/*
 * Fonction : diagonale_gagnante
 * Role : verifie les deux diagonales de la grille
 * Parametres :
 *   grille : la grille de jeu
 *   joueur : le symbole teste
 * Retour : 1 si une diagonale est gagnante, 0 sinon
 */
static int diagonale_gagnante(char grille[TAILLE][TAILLE], char joueur)
{
    int position;
    int diagonale = 1;
    int anti_diagonale = 1;

    for (position = 0; position < TAILLE; position++) {
        if (grille[position][position] != joueur)
            diagonale = 0;
        if (grille[position][TAILLE - 1 - position] != joueur)
            anti_diagonale = 0;
    }
    return diagonale || anti_diagonale;
}

/*
 * Fonction : a_gagne
 * Role : determine si le joueur a aligne trois symboles
 * Parametres :
 *   grille : la grille de jeu
 *   joueur : le symbole teste (JOUEUR_X ou JOUEUR_O)
 * Retour : 1 si le joueur a gagne, 0 sinon
 */
int a_gagne(char grille[TAILLE][TAILLE], char joueur)
{
    int indice;

    if (joueur != JOUEUR_X && joueur != JOUEUR_O)
        return 0;
    for (indice = 0; indice < TAILLE; indice++) {
        if (ligne_ou_colonne_gagnante(grille, joueur, indice))
            return 1;
    }
    return diagonale_gagnante(grille, joueur);
}

/*
 * Fonction : grille_pleine
 * Role : indique si aucune case vide ne reste sur la grille
 * Parametres :
 *   grille : la grille de jeu actuelle
 * Retour : 1 si la grille est pleine, 0 sinon
 */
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

/*
 * Fonction : etat_partie
 * Role : determine le resultat de la partie (une victoire est prioritaire,
 *        ce qui evite de confondre une victoire a la 9e case avec un match nul)
 * Parametres :
 *   grille : la grille de jeu actuelle
 * Retour : EN_COURS, VICTOIRE_X, VICTOIRE_O ou MATCH_NUL
 */
int etat_partie(char grille[TAILLE][TAILLE])
{
    if (a_gagne(grille, JOUEUR_X))
        return VICTOIRE_X;

    if (a_gagne(grille, JOUEUR_O))
        return VICTOIRE_O;

    if (grille_pleine(grille))
        return MATCH_NUL;

    return EN_COURS;
}

/*
 * Fonction : nombre_cases_libres
 * Role : compte les cases encore vides de la grille
 * Parametres :
 *   grille : la grille de jeu actuelle
 * Retour : le nombre de cases libres (de 0 a TAILLE * TAILLE)
 */
int nombre_cases_libres(char grille[TAILLE][TAILLE])
{
    int i;
    int j;
    int libres = 0;

    for (i = 0; i < TAILLE; i++)
    {
        for (j = 0; j < TAILLE; j++)
        {
            if (grille[i][j] == VIDE)
                libres++;
        }
    }

    return libres;
}
