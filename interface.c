#include <stdio.h>
#include <string.h>
#include "interface.h"

void initialiser_grille(char grille[TAILLE][TAILLE])
{
    int ligne;
    int colonne;

    for (ligne = 0; ligne < TAILLE; ligne++)
        {
        for (colonne = 0; colonne < TAILLE; colonne++)
         {
            grille[ligne][colonne] = VIDE;
         }
        }
}

void afficher_grille(char grille[TAILLE][TAILLE])
{
    int ligne;
    int colonne;

    for (ligne = 0; ligne < TAILLE; ligne++)
        {
        for (colonne = 0; colonne < TAILLE; colonne++)
            {
            if (grille[ligne][colonne] == VIDE) {
                printf("%d", ligne * TAILLE + colonne + 1);
            }
            else
            {
                printf("%c", grille[ligne][colonne]);
            }

            if (colonne < TAILLE - 1)
                {
                    printf(" | ");
                }
            }

        printf("\n");

        if (ligne < TAILLE - 1)
        {
            printf("--+---+--\n");
        }
        }
}

int case_libre(char grille[TAILLE][TAILLE], int numero)
{
    int ligne;
    int colonne;

    if (numero < 1 || numero > TAILLE * TAILLE)
    {
        return 0;
    }

    ligne = (numero - 1) / TAILLE;
    colonne = (numero - 1) % TAILLE;

    return grille[ligne][colonne] == VIDE;
}

void jouer_coup(char grille[TAILLE][TAILLE], int numero, char joueur)
{
    int ligne;
    int colonne;

    if (joueur != JOUEUR_X && joueur != JOUEUR_O)
    {
        return;
    }

    if (!case_libre(grille, numero))
    {
        return;
    }

    ligne = (numero - 1) / TAILLE;
    colonne = (numero - 1) % TAILLE;

    grille[ligne][colonne] = joueur;
}

int saisir_coup(char grille[TAILLE][TAILLE])
{
    char saisie[100];
    char caractere_en_trop;
    int numero;
    int longueur;

    while (1) {
        printf("Votre coup (1-9) : ");

        if (fgets(saisie, sizeof(saisie), stdin) == NULL)
        {
            return 0;
        }

      
        longueur = (int)strlen(saisie);
        if (longueur > 0 && saisie[longueur - 1] != '\n') {
            int caractere;

            while ((caractere = getchar()) != '\n' && caractere != EOF) {
               
            }

            printf("Saisie trop longue. Entrez un nombre de 1 a 9.\n");
            continue;
        }

        if (sscanf(saisie, " %d %c", &numero, &caractere_en_trop) != 1) {
            printf("Saisie invalide. Entrez un chiffre de 1 a 9.\n");
            continue;
        }

        if (numero < 1 || numero > TAILLE * TAILLE) {
            printf("Le numero doit etre compris entre 1 et 9.\n");
            continue;
        }

        if (!case_libre(grille, numero)) {
            printf("Cette case est deja occupee.\n");
            continue;
        }

        return numero;
    }
}
