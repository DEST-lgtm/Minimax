#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"

static void afficher_options_menu(void)
{
    printf("\n======= MORPION MINIMAX =======\n");
    printf("1. Jouer contre l'ordinateur\n");
    printf("2. Jouer a deux\n");
    printf("3. Voir les regles\n");
    printf("4. Quitter\n");
}

/* Vérifie la saisie et recommence tant que le choix reste hors de l’intervalle autorisé. */
static int lire_entier_intervalle(const char *invite, int min, int max,
                                  int afficher_menu_complet)
{
    char tampon[128];
    int valeur = 0;
    char reste = '\0';

    while (1)
    {
        if (afficher_menu_complet)
        {
            afficher_options_menu();
        }

        printf("%s", invite);
        if (fgets(tampon, sizeof(tampon), stdin) == NULL)
        {
            if (feof(stdin))
            {
                printf("\nFin des entrees. Fermeture du programme.\n");
                exit(EXIT_SUCCESS);
            }

            perror("Erreur lors de la lecture");
            exit(EXIT_FAILURE);
        }

        /* Si la ligne depasse le tampon, on vide le reste de la saisie. */
        if (strchr(tampon, '\n') == NULL)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
        }

        if (sscanf(tampon, " %d %c", &valeur, &reste) == 1 &&
            valeur >= min && valeur <= max)
        {
            return valeur;
        }

        printf("Saisie invalide. Veuillez entrer un choix entre %d et %d.\n",
               min, max);
    }
}

int afficher_menu(void)
{
    return lire_entier_intervalle("Votre choix : ", 1, 4, 1);
}

int choisir_niveau(void)
{
    return lire_entier_intervalle("Niveau (1 = facile, 2 = expert) : ", 1, 2, 0);
}

int choisir_premier_joueur(void)
{
    int choix = lire_entier_intervalle(
        "Qui commence ? (1 = vous, 2 = ordinateur, 3 = hasard) : ", 1, 3, 0);

    if (choix == 3)
    {
        int tire = (rand() % 2) + 1;
        printf("Tirage au sort : %s commence.\n",
               (tire == 1) ? "vous" : "l'ordinateur");
        return tire;
    }

    return choix;
}

void afficher_score(int victoires_joueur, int victoires_ia, int nuls)
{
    printf("\n--- SCORE CUMULE ---\n");
    printf("Joueur (X) : %d | Ordinateur / J2 (O) : %d | Matchs nuls : %d\n",
           victoires_joueur, victoires_ia, nuls);
    printf("--------------------\n");
}

void afficher_regles(void)
{
    printf("\n=== REGLES DU MORPION ===\n");
    printf("Deux joueurs (X et O) jouent a tour de role sur une grille 3x3.\n");
    printf("Le premier qui aligne 3 symboles identiques (ligne, colonne ou diagonale) gagne.\n");
    printf("Si les 9 cases sont remplies sans vainqueur, il y a match nul.\n\n");
    printf("Numerotation des cases :\n");
    printf(" 1 | 2 | 3\n");
    printf("---+---+---\n");
    printf(" 4 | 5 | 6\n");
    printf("---+---+---\n");
    printf(" 7 | 8 | 9\n\n");
}
