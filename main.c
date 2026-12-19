#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "morpion.h"
#include "menu.h"
#include "partie.h"

/* Choix possibles dans le menu principal (voir afficher_menu). */
#define MENU_CONTRE_ORDINATEUR 1
#define MENU_A_DEUX 2
#define MENU_REGLES 3
#define MENU_QUITTER 4

/*
 * Fonction : jouer_contre_ordinateur
 * Role : demande le niveau et le premier joueur, puis enchaine les parties
 *        tant que le joueur veut rejouer (memes reglages a chaque partie)
 * Parametres :
 *   score : tableau de 3 entiers (victoires du joueur, de l'ordinateur, nuls)
 * Retour : aucun
 */
static void jouer_contre_ordinateur(int *score)
{
    int niveau = choisir_niveau();
    int premier = choisir_premier_joueur();

    do
    {
        partie_contre_ia(niveau, premier, score);
        afficher_score(score[0], score[1], score[2]);
    } while (proposer_rejouer());
}

/*
 * Fonction : jouer_a_deux
 * Role : enchaine les parties a deux joueurs tant que le joueur veut rejouer
 * Parametres :
 *   score : tableau de 3 entiers (victoires de X, de O, nuls)
 * Retour : aucun
 */
static void jouer_a_deux(int *score)
{
    do
    {
        partie_a_deux(score);
        afficher_score(score[0], score[1], score[2]);
    } while (proposer_rejouer());
}

/*
 * Fonction : main
 * Role : point d'entree du jeu. Il ne fait que boucler sur le menu et lancer
 *        le bon mode ; toute la logique (regles, IA, saisie) reste dans les modules.
 * Parametres : aucun
 * Retour : 0 a la fermeture normale du programme
 */
int main(void)
{
    /* Scores cumules depuis le lancement du programme :
       score[0] = victoires du joueur (X)
       score[1] = victoires de l'ordinateur ou du joueur 2 (O)
       score[2] = matchs nuls */
    int score[3] = {0, 0, 0};
    int choix;

    /* Les modules menu et partie utilisent rand() (tirage au sort du premier
       joueur, niveau facile) : on initialise le hasard une seule fois ici. */
    srand((unsigned int)time(NULL));

    do
    {
        choix = afficher_menu();

        if (choix == MENU_CONTRE_ORDINATEUR)
            jouer_contre_ordinateur(score);
        else if (choix == MENU_A_DEUX)
            jouer_a_deux(score);
        else if (choix == MENU_REGLES)
            afficher_regles();
    } while (choix != MENU_QUITTER);

    afficher_score(score[0], score[1], score[2]);
    printf("Merci d'avoir joue, a bientot !\n");

    return 0;
}
