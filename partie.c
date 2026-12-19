#include <stdio.h>
#include <stdlib.h>

#include "regles.h"
#include "menu.h"
#include "interface.h"
#include "ia.h"
#include "partie.h"

/* Choisit une case libre au hasard pour le niveau facile. */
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

/* Annonce le résultat et met à jour le compteur correspondant. */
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

/* Effectue et affiche le coup de l'ordinateur selon le niveau choisi. */
static void jouer_coup_ordinateur(char grille[TAILLE][TAILLE], int niveau)
{
    int coup;

    if (niveau == 1) {
        coup = coup_aleatoire(grille);
        printf("L'ordinateur joue en %d.\n", coup);
    } else {
        reinitialiser_compteur();
        coup = meilleur_coup(grille, JOUEUR_O, JOUEUR_X);
        printf("L'ordinateur joue en %d. Positions explorees : %ld\n",
               coup, positions_explorees());
    }

    if (coup != 0)
        jouer_coup(grille, coup, JOUEUR_O);
    afficher_grille(grille);
}

/* Lit et applique le coup humain ; renvoie 0 si les entrées sont terminées. */
static int jouer_coup_humain(char grille[TAILLE][TAILLE])
{
    int coup = saisir_coup(grille);

    if (coup == 0)
        return 0;

    jouer_coup(grille, coup, JOUEUR_X);
    afficher_grille(grille);
    return 1;
}

/* Enchaîne une partie entre deux joueurs humains, X commençant. */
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

/* Déroule le tour de l'humain ; renvoie 0 si la saisie est interrompue. */
static int tour_humain(char grille[TAILLE][TAILLE])
{
    return jouer_coup_humain(grille);
}

/* Déroule le tour de l'ordinateur avec le niveau demandé. */
static void tour_ordinateur(char grille[TAILLE][TAILLE], int niveau)
{
    jouer_coup_ordinateur(grille, niveau);
}

/* Joue une partie contre l'IA : X est humain, O est ordinateur. */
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
