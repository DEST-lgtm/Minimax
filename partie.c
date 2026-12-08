#include <stdio.h>
#include <stdlib.h>

#include "regles.h"
#include "menu.h"
#include "interface.h"
#include "ia.h"
#include "partie.h"

/* Choisit au hasard une case libre et renvoie son numero de 1 a 9. */
int coup_aleatoire(char grille[TAILLE][TAILLE])
{
    int coup;

    if (grille_pleine(grille))
        return 0;

    do
    {
        coup = rand() % (TAILLE * TAILLE) + 1;
    } while (!case_libre(grille, coup));

    return coup;
}

/* Enchaine les tours de deux joueurs humains et met a jour le score. */
void partie_a_deux(int *score)
{
    char grille[TAILLE][TAILLE];
    char joueur = JOUEUR_X;
    EtatPartie resultat;

    if (score == NULL)
        return;

    initialiser_grille(grille);
    afficher_grille(grille);

    while ((resultat = etat_partie(grille)) == EN_COURS)
    {
        int coup = saisir_coup(grille);

        if (coup == 0) /* Fin de l'entree standard. */
            return;

        jouer_coup(grille, coup, joueur);
        afficher_grille(grille);

        joueur = (joueur == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;
    }

    if (resultat == VICTOIRE_X)
        score[0]++;
    else if (resultat == VICTOIRE_O)
        score[1]++;
    else
        score[2]++;
}

/* Lance une partie contre l'IA : niveau 1 aleatoire, niveau 2 Minimax.
   premier vaut 1 si l'humain commence, 2 si l'IA commence. */
void partie_contre_ia(int niveau, int premier, int *score)
{
    char grille[TAILLE][TAILLE];
    char symbole_humain;
    char symbole_ia;
    char joueur;
    EtatPartie resultat;

    if (score == NULL)
        return;

    if (niveau != 1 && niveau != 2)
        niveau = choisir_niveau();

    if (premier != 1 && premier != 2)
        premier = choisir_premier_joueur();

    symbole_humain = (premier == 1) ? JOUEUR_X : JOUEUR_O;
    symbole_ia = (symbole_humain == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;
    joueur = JOUEUR_X;

    initialiser_grille(grille);
    afficher_grille(grille);

    while ((resultat = etat_partie(grille)) == EN_COURS)
    {
        int coup;

        if (joueur == symbole_humain)
        {
            coup = saisir_coup(grille);
            if (coup == 0)
                return;
        }
        else
        {
            if (niveau == 1)
                coup = coup_aleatoire(grille);
            else
            {
                reinitialiser_compteur();
                coup = meilleur_coup(grille, symbole_ia, symbole_humain);
            }

            if (coup == 0)
                break;

            printf("L'ordinateur joue en case %d.\n", coup);
        }

        jouer_coup(grille, coup, joueur);
        afficher_grille(grille);

        joueur = (joueur == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;
    }

    resultat = etat_partie(grille);

    if ((resultat == VICTOIRE_X && symbole_humain == JOUEUR_X) ||
        (resultat == VICTOIRE_O && symbole_humain == JOUEUR_O))
        score[0]++;
    else if (resultat == VICTOIRE_X || resultat == VICTOIRE_O)
        score[1]++;
    else if (resultat == MATCH_NUL)
        score[2]++;
}
