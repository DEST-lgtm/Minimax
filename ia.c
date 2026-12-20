#include "ia.h"
#include "regles.h"

/* Note d'une victoire de l'ordinateur ; on en retire la profondeur pour
   preferer une victoire rapide (voir minimax). */
#define NOTE_VICTOIRE 10

/* Nombre d'appels a minimax() : c'est la seule variable globale du projet. */
static long compteur_positions = 0;

/*
 * Fonction : evaluer_coup
 * Role : joue un coup dans la case (ligne, colonne), note la position obtenue
 *        avec minimax(), puis annule le coup (la grille est rendue comme recue)
 * Parametres :
 *   grille : la grille de jeu
 *   ligne, colonne : la case libre a essayer
 *   profondeur : profondeur de la position actuelle
 *   est_max : 1 si c'est a l'ordinateur de jouer, 0 si c'est a l'humain
 *   ia, humain : les symboles des deux joueurs
 * Retour : la note de la position apres ce coup
 */
static int evaluer_coup(char grille[TAILLE][TAILLE], int ligne, int colonne,
                        int profondeur, int est_max, char ia, char humain)
{
    int note;

    grille[ligne][colonne] = est_max ? ia : humain;
    note = minimax(grille, profondeur + 1, !est_max, ia, humain);
    grille[ligne][colonne] = VIDE; /* on annule le coup */

    return note;
}

/*
 * Fonction : explorer_coups
 * Role : essaie chaque case libre et garde la meilleure note (maximum pour l'ordinateur, minimum pour l'humain)
 * Parametres :
 *   grille : la grille de jeu
 *   profondeur : profondeur de la position actuelle
 *   est_max : 1 si c'est a l'ordinateur de jouer, 0 sinon
 *   ia, humain : les symboles des deux joueurs
 * Retour : la meilleure note trouvee
 */
static int explorer_coups(char grille[TAILLE][TAILLE], int profondeur,
                           int est_max, char ia, char humain)
{
    int meilleur_score = 0;
    int premier = 1;
    int ligne;
    int colonne;

    for (ligne = 0; ligne < TAILLE; ligne++) {
        for (colonne = 0; colonne < TAILLE; colonne++) {
            int score;
            if (grille[ligne][colonne] != VIDE)
                continue;
            score = evaluer_coup(grille, ligne, colonne, profondeur,
                                 est_max, ia, humain);
            if (premier || (est_max && score > meilleur_score) ||
                (!est_max && score < meilleur_score)) {
                meilleur_score = score;
                premier = 0;
            }
        }
    }
    return meilleur_score;
}

/*
 * Fonction : minimax
 * Role : evalue recursivement une position ; MAX maximise la note et MIN la
 *        minimise pour l'ordinateur.
 * Parametres : grille, profondeur, indicateur MAX/MIN, symbole IA et humain.
 * Retour : note de la position (victoire, defaite ou match nul).
 */
int minimax(char grille[TAILLE][TAILLE], int profondeur, int est_max,
            char ia, char humain)
{
    compteur_positions++;
    if (a_gagne(grille, ia))
        return NOTE_VICTOIRE - profondeur;
    if (a_gagne(grille, humain))
        return profondeur - NOTE_VICTOIRE;
    if (grille_pleine(grille))
        return 0;
    return explorer_coups(grille, profondeur, est_max, ia, humain);
}

/*
 * Fonction : meilleur_coup
 * Role : trouve le meilleur coup de l'ordinateur grace a Minimax
 * Parametres :
 *   grille : la grille de jeu actuelle
 *   ia : le symbole de l'ordinateur
 *   humain : le symbole du joueur humain
 * Retour : le numero de la case (1 a 9) a jouer, ou -1 si la grille est pleine
 * Remarque (EF-45) : les cases sont testees dans l'ordre de 1 a 9 et, si plusieurs
 *   coups ont la meme note, on garde le premier trouve : l'ordinateur est donc deterministe.
 */
int meilleur_coup(char grille[TAILLE][TAILLE], char ia, char humain)
{
    int meilleur_score = 0;
    int meilleur_case = -1;
    int premier = 1;
    int score;
    int i;
    int j;

    for (i = 0; i < TAILLE; i++)
    {
        for (j = 0; j < TAILLE; j++)
        {
            if (grille[i][j] == VIDE)
            {
                /* Racine = profondeur -1 : la reponse de l'humain est a la profondeur 0. */
                score = evaluer_coup(grille, i, j, -1, 1, ia, humain);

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

/*
 * Fonction : positions_explorees
 * Role : donne le nombre d'appels a minimax() depuis la derniere remise a zero
 * Parametres : aucun
 * Retour : le nombre de positions explorees
 */
long positions_explorees(void)
{
    return compteur_positions;
}

/*
 * Fonction : reinitialiser_compteur
 * Role : remet le compteur de positions a zero
 * Parametres : aucun
 * Retour : aucun
 */
void reinitialiser_compteur(void)
{
    compteur_positions = 0;
}
