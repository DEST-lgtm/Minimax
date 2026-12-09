#include <stdio.h>
#include <string.h>
#include "interface.h"

/* Codes couleur ANSI pour afficher les symboles dans le terminal. */
#define COULEUR_JAUNE "\x1b[33m"
#define COULEUR_BLEU  "\x1b[34m"
#define COULEUR_ROUGE "\x1b[31m"
#define COULEUR_RESET "\x1b[0m"

/* Initialise les neuf cases avec la valeur VIDE. */
void initialiser_grille(char grille[TAILLE][TAILLE])
{
    int ligne;
    int colonne;

    for (ligne = 0; ligne < TAILLE; ligne++) {
        for (colonne = 0; colonne < TAILLE; colonne++) {
            grille[ligne][colonne] = VIDE;
        }
    }
}

/* Affiche les cases libres en jaune, X en bleu et O en rouge. */
void afficher_grille(char grille[TAILLE][TAILLE])
{
    int ligne;
    int colonne;
    char symbole;

    for (ligne = 0; ligne < TAILLE; ligne++) {
        for (colonne = 0; colonne < TAILLE; colonne++) {
            symbole = grille[ligne][colonne];

            if (symbole == VIDE) {
                printf(COULEUR_JAUNE "%d" COULEUR_RESET,
                       ligne * TAILLE + colonne + 1);
            } else if (symbole == JOUEUR_X) {
                printf(COULEUR_BLEU "%c" COULEUR_RESET, symbole);
            } else if (symbole == JOUEUR_O) {
                printf(COULEUR_ROUGE "%c" COULEUR_RESET, symbole);
            } else {
                /* Affiche toute autre valeur sans couleur particulière. */
                printf("%c", symbole);
            }

            if (colonne < TAILLE - 1) {
                printf(" | ");
            }
        }

        printf("\n");

        if (ligne < TAILLE - 1) {
            printf("--+---+--\n");
        }
    }
}

/* Renvoie 1 si le numéro désigne une case valide et libre, sinon 0. */
int case_libre(char grille[TAILLE][TAILLE], int numero)
{
    int ligne;
    int colonne;

    if (numero < 1 || numero > TAILLE * TAILLE) {
        return 0;
    }

    ligne = (numero - 1) / TAILLE;
    colonne = (numero - 1) % TAILLE;

    return grille[ligne][colonne] == VIDE;
}

/* Place le symbole du joueur dans la case choisie si le coup est valide. */
void jouer_coup(char grille[TAILLE][TAILLE], int numero, char joueur)
{
    int ligne;
    int colonne;

    if (joueur != JOUEUR_X && joueur != JOUEUR_O) {
        return;
    }

    if (!case_libre(grille, numero)) {
        return;
    }

    ligne = (numero - 1) / TAILLE;
    colonne = (numero - 1) % TAILLE;

    grille[ligne][colonne] = joueur;
}

/* Demande un coup jusqu'à obtenir un numéro valide correspondant à une case libre. */
int saisir_coup(char grille[TAILLE][TAILLE])
{
    char saisie[100];
    char caractere_en_trop;
    int numero;
    int longueur;

    while (1) {
        printf("Votre coup (1-9) : ");

        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            return 0;
        }

        /* Vide le reste de la ligne si la saisie dépasse le tampon. */
        longueur = (int)strlen(saisie);
        if (longueur > 0 && saisie[longueur - 1] != '\n') {
            int caractere;

            while ((caractere = getchar()) != '\n' && caractere != EOF) {
                /* Ignore le reste de la ligne. */
            }

            printf("Saisie trop longue. Entrez un nombre de 1 a 9.\n");
            continue;
        }

        /* Vérifie que la saisie contient un entier sans caractère supplémentaire. */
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
