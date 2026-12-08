/*
 * Programme de test : IA contre IA
 * Fait s'affronter deux intelligences artificielles Minimax.
 * Utilise les modules existants du projet (regles, ia, interface...).
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../morpion.h"
#include "../regles.h"
#include "../ia.h"
#include "../interface.h"

int main(void)
{
    char grille[TAILLE][TAILLE];
    char joueur = JOUEUR_X;
    EtatPartie resultat;
    int coup;
    int tour = 0;

    srand((unsigned int)time(NULL));

    initialiser_grille(grille);
    printf("=== Partie IA (Minimax) contre IA (Minimax) ===\n\n");
    afficher_grille(grille);

    while ((resultat = etat_partie(grille)) == EN_COURS)
    {
        char adversaire = (joueur == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;

        coup = meilleur_coup(grille, joueur, adversaire);

        if (coup < 1 || coup > 9)
        {
            printf("Erreur : aucun coup valide trouvé.\n");
            break;
        }

        jouer_coup(grille, coup, joueur);
        tour++;

        printf("Tour %d – Joueur %c joue la case %d\n", tour, joueur, coup);
        afficher_grille(grille);

        joueur = adversaire;
    }

    if (resultat == VICTOIRE_X)
        printf("Victoire du joueur X !\n");
    else if (resultat == VICTOIRE_O)
        printf("Victoire du joueur O !\n");
    else if (resultat == MATCH_NUL)
        printf("Match nul.\n");
    else
        printf("Partie interrompue.\n");

    return 0;
}
