#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "morpion.h"
#include "menu.h"
#include "partie.h"

/* Point d'entree du jeu : il ne fait que boucler sur le menu et lancer
   le bon mode. Toute la logique (regles, IA, saisie) reste dans les modules. */
int main(void)
{
    /* Scores cumules depuis le lancement du programme :
       score[0] = victoires du joueur (X)
       score[1] = victoires de l'ordinateur ou du joueur 2 (O)
       score[2] = matchs nuls */
    int score[3] = {0, 0, 0};
    int choix;

    /* Les modules menu et partie utilisent rand() (tirage au sort du
       premier joueur, niveau facile) : on initialise le hasard une seule fois ici. */
    srand((unsigned int)time(NULL));

    do
    {
        choix = afficher_menu();

        switch (choix)
        {
        case 1:
        {
            int niveau = choisir_niveau();
            int premier = choisir_premier_joueur();

            partie_contre_ia(niveau, premier, score);
            afficher_score(score[0], score[1], score[2]);
            break;
        }
        case 2:
            partie_a_deux(score);
            afficher_score(score[0], score[1], score[2]);
            break;
        case 3:
            afficher_regles();
            break;
        default:
            /* choix == 4 : on sort de la boucle */
            break;
        }
    } while (choix != 4);

    afficher_score(score[0], score[1], score[2]);
    printf("Merci d'avoir joue, a bientot !\n");

    return 0;
}
