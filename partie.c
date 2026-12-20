#include <stdio.h>
#include <stdlib.h>

#include "regles.h"
#include "menu.h"
#include "interface.h"
#include "ia.h"
#include "partie.h"

/*
 * Fonction : coup_aleatoire
 * Rôle : choisit une case libre au hasard (niveau facile)
 * Paramètres :
 *   grille : la grille de jeu
 * Retour : le numero de la case (1 a 9), ou 0 si la grille est pleine
 */
int coup_aleatoire(char grille[TAILLE][TAILLE])
{
    int coup;

    if (grille_pleine(grille))
        return 0;

    do {
        coup = rand() % (TAILLE * TAILLE) + 1;
    } while (!case_libre(grille, coup));

    return coup;
}

/*
 * Fonction : enregistrer_resultat
 * Rôle : annonce le resultat de la partie et met a jour le score
 * Paramètres :
 *   resultat : VICTOIRE_X, VICTOIRE_O ou MATCH_NUL
 *   score : tableau de 3 entiers (victoires du joueur, de l'ordinateur, nuls)
 * Retour : aucun
 */
static void enregistrer_resultat(int resultat, int *score)
{
    if (resultat == VICTOIRE_X) {
        printf("Victoire de X !\n");
        score[0]++;
    } else if (resultat == VICTOIRE_O) {
        printf("Victoire de O !\n");
        score[1]++;
    } else {
        printf("Match nul !\n");
        score[2]++;
    }
}

/*
 * Fonction : jouer_coup_ordinateur
 * Rôle : joue et affiche le coup de l'ordinateur selon le niveau
 * Paramètres :
 *   grille : la grille de jeu
 *   niveau : 1 (facile) ou 2 (expert)
 * Retour : aucun
 */
static void jouer_coup_ordinateur(char grille[TAILLE][TAILLE], int niveau)
{
    int coup;

    if (niveau == 1) {
        coup = coup_aleatoire(grille);
        printf(COULEUR_VERT "L'ordinateur joue en %d." COULEUR_RESET "\n", coup);
    } else {
        reinitialiser_compteur();
        coup = meilleur_coup(grille, JOUEUR_O, JOUEUR_X);
        printf(COULEUR_VERT "L'ordinateur joue en %d. Positions explorees : %ld"
               COULEUR_RESET "\n", coup, positions_explorees());
    }

    if (coup != 0)
        jouer_coup(grille, coup, JOUEUR_O);
    afficher_grille(grille);
}

/*
 * Fonction : jouer_coup_humain
 * Rôle : lit, applique et affiche le coup du joueur humain (X)
 * Paramètres :
 *   grille : la grille de jeu
 * Retour : 1 si le coup a ete joue, 0 si les entrees sont terminees
 */
static int jouer_coup_humain(char grille[TAILLE][TAILLE])
{
    int coup = saisir_coup(grille);

    if (coup == 0)
        return 0;

    jouer_coup(grille, coup, JOUEUR_X);
    afficher_grille(grille);
    return 1;
}

/*
 * Fonction : partie_a_deux
 * Rôle : deroule une partie entre deux joueurs humains, X commencant
 * Paramètres :
 *   score : tableau de 3 entiers mis a jour a la fin de la partie
 * Retour : aucun
 */
void partie_a_deux(int *score)
{
    char grille[TAILLE][TAILLE];
    char joueur = JOUEUR_X;
    int resultat;

    if (score == NULL)
        return;

    initialiser_grille(grille);
    afficher_grille(grille);

    while ((resultat = etat_partie(grille)) == EN_COURS) {
        int coup = saisir_coup(grille);

        if (coup == 0)
            return;
        jouer_coup(grille, coup, joueur);
        afficher_grille(grille);
        joueur = (joueur == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;
    }

    enregistrer_resultat(resultat, score);
}

/*
 * Fonction : tour_humain
 * Rôle : deroule le tour de l'humain
 * Paramètres :
 *   grille : la grille de jeu
 * Retour : 1 si le coup a ete joue, 0 si la saisie est interrompue
 */
static int tour_humain(char grille[TAILLE][TAILLE])
{
    return jouer_coup_humain(grille);
}

/*
 * Fonction : tour_ordinateur
 * Rôle : deroule le tour de l'ordinateur avec le niveau demande
 * Paramètres :
 *   grille : la grille de jeu
 *   niveau : 1 (facile) ou 2 (expert)
 * Retour : aucun
 */
static void tour_ordinateur(char grille[TAILLE][TAILLE], int niveau)
{
    jouer_coup_ordinateur(grille, niveau);
}

/*
 * Fonction : partie_contre_ia
 * Rôle : joue une partie complete contre l'ordinateur (X humain, O ordinateur)
 * Paramètres :
 *   niveau : 1 (facile) ou 2 (expert)
 *   premier : 1 si l'humain commence, 2 si c'est l'ordinateur
 *   score : tableau de 3 entiers mis a jour a la fin de la partie
 * Retour : aucun
 */
void partie_contre_ia(int niveau, int premier, int *score)
{
    char grille[TAILLE][TAILLE];
    int resultat;

    if (score == NULL || (niveau != 1 && niveau != 2) ||
        (premier != 1 && premier != 2))
        return;

    initialiser_grille(grille);
    afficher_grille(grille);

    while (etat_partie(grille) == EN_COURS) {
        if (premier == 1) {
            if (!tour_humain(grille))
                return;
            if (etat_partie(grille) == EN_COURS)
                tour_ordinateur(grille, niveau);
        } else {
            tour_ordinateur(grille, niveau);
            if (etat_partie(grille) == EN_COURS && !tour_humain(grille))
                return;
        }
    }

    resultat = etat_partie(grille);
    enregistrer_resultat(resultat, score);
}
