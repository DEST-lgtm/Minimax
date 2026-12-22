#include <stdio.h>
#include <string.h>
#include "interface.h"

/* Codes couleur ANSI pour afficher les symboles dans le terminal
   (verifies sous Linux et sous Windows 11). */
#define COULEUR_JAUNE "\x1b[33m"
#define COULEUR_BLEU  "\x1b[34m"
#define COULEUR_ROUGE "\x1b[31m"
#define COULEUR_RESET "\x1b[0m"

/*
 * Fonction : initialiser_grille
 * Role : initialise les neuf cases avec la valeur VIDE.
 * Parametres : grille, tableau de jeu a initialiser.
 * Retour : aucun.
 */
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

/*
 * Fonction : afficher_case
 * Role : affiche un symbole ou un numero de case avec la couleur du joueur
 * Parametres :
 *   symbole : contenu de la case (VIDE, JOUEUR_X ou JOUEUR_O)
 *   numero : numero de la case (1 a 9), affiche si la case est libre
 * Retour : aucun
 */
static void afficher_case(char symbole, int numero)
{
    if (symbole == VIDE)
        printf(COULEUR_JAUNE "%d" COULEUR_RESET, numero);
    else if (symbole == JOUEUR_X)
        printf(COULEUR_BLEU "%c" COULEUR_RESET, symbole);
    else if (symbole == JOUEUR_O)
        printf(COULEUR_ROUGE "%c" COULEUR_RESET, symbole);
    else
        printf("%c", symbole);
}

/*
 * Fonction : afficher_grille
 * Role : affiche la grille ; les cases libres montrent leur numero
 * Parametres :
 *   grille : la grille de jeu
 * Retour : aucun
 */
void afficher_grille(char grille[TAILLE][TAILLE])
{
    int ligne;
    int colonne;

    for (ligne = 0; ligne < TAILLE; ligne++) {
        for (colonne = 0; colonne < TAILLE; colonne++) {
            int numero = ligne * TAILLE + colonne + 1;
            afficher_case(grille[ligne][colonne], numero);
            if (colonne < TAILLE - 1)
                printf(" | ");
        }
        printf("\n");
        if (ligne < TAILLE - 1)
            printf("--+---+--\n");
    }
}

/*
 * Fonction : case_libre
 * Role : verifie qu'un numero designe une case valide et libre.
 * Parametres : grille, et numero de case entre 1 et 9.
 * Retour : 1 si la case est libre, 0 sinon.
 */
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

/*
 * Fonction : jouer_coup
 * Role : place le symbole du joueur si le coup est valide.
 * Parametres : grille, numero de case, symbole du joueur.
 * Retour : aucun.
 */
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

/*
 * Fonction : vider_reste_ligne
 * Role : lit et ignore la fin d'une ligne trop longue pour eviter une fausse saisie suivante
 * Parametres : aucun
 * Retour : aucun
 */
static void vider_reste_ligne(void)
{
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        /* Le contenu restant est volontairement ignore. */
    }
}

/*
 * Fonction : ligne_complete
 * Role : indique si la ligne lue tient dans le tampon et se termine par un retour a la ligne
 * Parametres :
 *   saisie : la ligne lue avec fgets
 * Retour : 1 si la ligne est complete, 0 sinon (le reste de la ligne est alors vide)
 */
static int ligne_complete(const char *saisie)
{
    size_t longueur = strlen(saisie);

    if (longueur > 0 && saisie[longueur - 1] == '\n')
        return 1;

    vider_reste_ligne();
    return 0;
}

/*
 * Fonction : convertir_coup
 * Role : convertit une ligne en entier, sans accepter de texte supplementaire
 * Parametres :
 *   saisie : la ligne lue
 *   numero : adresse ou ranger l'entier lu
 * Retour : 1 si la conversion a reussi, 0 sinon
 */
static int convertir_coup(const char *saisie, int *numero)
{
    char caractere_en_trop;

    return sscanf(saisie, " %d %c", numero, &caractere_en_trop) == 1;
}

/*
 * Fonction : saisir_coup
 * Role : demande un numero valide correspondant a une case libre.
 * Parametres : grille, etat actuel du jeu.
 * Retour : numero de case valide, ou 0 si les entrees sont terminees.
 */
int saisir_coup(char grille[TAILLE][TAILLE])
{
    char saisie[100];
    int numero;

    while (1) {
        printf("Votre coup (1-9) : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL)
            return 0;
        if (!ligne_complete(saisie)) {
            printf("Saisie trop longue. Entrez un nombre de 1 a 9.\n");
            continue;
        }
        if (!convertir_coup(saisie, &numero)) {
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
