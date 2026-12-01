#include <stdio.h>
#include <string.h>
#include "interface.h"


void initialiser_grille(char grille[TAILLE][TAILLE])
{
    int i;
    for (i = 0; i < TAILLE * TAILLE; i++)
        grille[i / TAILLE][i % TAILLE] = VIDE;
}

void afficher_grille(char grille[TAILLE][TAILLE])
{
    int ligne, colonne;
    for (ligne = 0; ligne < TAILLE; ligne++)
        {
        for (colonne = 0; colonne < TAILLE; colonne++) 
        {
            char c = grille[ligne][colonne];
            char affiche = c == VIDE ? '1' + ligne * TAILLE + colonne : c;
            const char *couleur = c == VIDE ? COULEUR_JAUNE : c == JOUEUR_X ? COULEUR_BLEU : COULEUR_ROUGE;
            printf(" %s%c%s ", couleur, affiche, COULEUR_RESET);
            if (colonne < TAILLE - 1) printf("|");
        }
        printf("\n");
        if (ligne < TAILLE - 1) printf("---+---+---\n");
    }
}

int case_libre(char grille[TAILLE][TAILLE], int numero)
{
    int i;
    if (numero < 1 || numero > TAILLE * TAILLE) return 0;
    i = numero - 1;
    return grille[i / TAILLE][i % TAILLE] == VIDE;
}

{
    int i;
    if ((joueur != JOUEUR_X && joueur != JOUEUR_O) || !case_libre(grille, numero)) return;
    i = numero - 1;
    grille[i / TAILLE][i % TAILLE] = joueur;
}

int saisir_coup(char grille[TAILLE][TAILLE])
{
    char ligne[128], extra;
    int numero, n;
    while (1) 
    {
        printf("Votre coup (1-9) : ");
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) return 0;
        n = (int)strlen(ligne);
        if (n > 0 && ligne[n - 1] != '\n' && !feof(stdin))
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf(COULEUR_ROUGE "Saisie trop longue. Reessayez.\n" COULEUR_RESET);
            continue;
        }
        if (sscanf(ligne, " %d %c", &numero, &extra) != 1)
        {
            printf(COULEUR_ROUGE "Saisie invalide : entrez un seul nombre.\n" COULEUR_RESET);
            continue;
        }
        if (numero < 1 || numero > TAILLE * TAILLE)
        {
            printf(COULEUR_ROUGE "Le numero doit etre compris entre 1 et 9.\n" COULEUR_RESET);
            continue;
        }
        if (!case_libre(grille, numero))
        {
            printf(COULEUR_ROUGE "Cette case est deja occupee.\n" COULEUR_RESET);
            continue;
        }
        return numero;
    }
}
