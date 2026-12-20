#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"

/*
 * Fonction : afficher_options_menu
 * Role : affiche les quatre options du menu principal
 * Parametres : aucun
 * Retour : aucun
 */
static void afficher_options_menu(void)
{
    printf("\n======= MORPION MINIMAX =======\n");
    printf("1. Jouer contre l'ordinateur\n");
    printf("2. Jouer a deux\n");
    printf("3. Voir les regles\n");
    printf("4. Quitter\n");
}

/*
 * Fonction : lire_ligne
 * Role : lit une ligne au clavier et gere la fin des entrees
 * Parametres :
 *   tampon : tableau ou ranger la ligne
 *   capacite : taille du tableau
 * Retour : aucun (le programme se ferme si les entrees sont terminees)
 */
static void lire_ligne(char *tampon, size_t capacite)
{
    if (fgets(tampon, capacite, stdin) == NULL) {
        if (feof(stdin)) {
            printf("\nFin des entrees. Fermeture du programme.\n");
            exit(EXIT_SUCCESS);
        }
        perror("Erreur lors de la lecture");
        exit(EXIT_FAILURE);
    }

    if (strchr(tampon, '\n') == NULL) {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            /* Vide la suite de la ligne trop longue. */
        }
    }
}

/*
 * Fonction : entier_valide
 * Role : convertit strictement une ligne en entier compris entre min et max
 * Parametres :
 *   tampon : la ligne lue
 *   min, max : bornes autorisees
 *   valeur : adresse ou ranger l'entier lu
 * Retour : 1 si la saisie est un entier autorise, 0 sinon
 */
static int entier_valide(const char *tampon, int min, int max, int *valeur)
{
    char reste;

    return sscanf(tampon, " %d %c", valeur, &reste) == 1 &&
           *valeur >= min && *valeur <= max;
}

/*
 * Fonction : lire_entier_intervalle
 * Role : redemande une saisie jusqu'a obtenir un entier autorise
 * Parametres :
 *   invite : message affiche avant la saisie
 *   min, max : bornes autorisees
 *   afficher_menu_complet : 1 pour reafficher le menu a chaque essai
 * Retour : l'entier valide saisi
 */
static int lire_entier_intervalle(const char *invite, int min, int max,
                                  int afficher_menu_complet)
{
    char tampon[128];
    int valeur;

    while (1) {
        if (afficher_menu_complet)
            afficher_options_menu();
        printf("%s", invite);
        lire_ligne(tampon, sizeof(tampon));
        if (entier_valide(tampon, min, max, &valeur))
            return valeur;
        printf("Saisie invalide. Veuillez entrer un choix entre %d et %d.\n",
               min, max);
    }
}

/*
 * Fonction : afficher_menu
 * Role : affiche le menu principal et lit le choix du joueur
 * Parametres : aucun
 * Retour : le choix valide (1 a 4)
 */
int afficher_menu(void)
{
    return lire_entier_intervalle("Votre choix : ", 1, 4, 1);
}

/*
 * Fonction : choisir_niveau
 * Role : demande le niveau de l'ordinateur
 * Parametres : aucun
 * Retour : 1 (facile) ou 2 (expert)
 */
int choisir_niveau(void)
{
    return lire_entier_intervalle("Niveau (1 = facile, 2 = expert) : ", 1, 2, 0);
}

/*
 * Fonction : choisir_premier_joueur
 * Role : demande qui commence ; le choix « hasard » est resolu par un tirage au sort
 * Parametres : aucun
 * Retour : 1 si l'humain commence, 2 si l'ordinateur commence
 */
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

/*
 * Fonction : proposer_rejouer
 * Role : apres une partie, propose de rejouer ou de revenir au menu (EF-03)
 * Parametres : aucun
 * Retour : 1 si le joueur veut rejouer, 0 s'il veut revenir au menu
 */
int proposer_rejouer(void)
{
    return lire_entier_intervalle("Rejouer (1) ou revenir au menu (2) ? ", 1, 2, 0) == 1;
}

/*
 * Fonction : afficher_score
 * Role : affiche le score cumule depuis le lancement du programme
 * Parametres :
 *   victoires_joueur : victoires du joueur (X)
 *   victoires_ia : victoires de l'ordinateur ou du joueur 2 (O)
 *   nuls : nombre de matchs nuls
 * Retour : aucun
 */
void afficher_score(int victoires_joueur, int victoires_ia, int nuls)
{
    printf("\n--- SCORE CUMULE ---\n");
    printf("Joueur (X) : %d | Ordinateur / J2 (O) : %d | Matchs nuls : %d\n",
           victoires_joueur, victoires_ia, nuls);
    printf("--------------------\n");
}

/*
 * Fonction : afficher_regles
 * Role : affiche les regles du jeu et la numerotation des cases de 1 a 9
 * Parametres : aucun
 * Retour : aucun
 */
void afficher_regles(void)
{
    printf("\n=== REGLES DU MORPION ===\n");
    printf("Deux joueurs (X et O) jouent a tour de role sur une grille 3x3.\n");
    printf("Le premier qui aligne 3 symboles identiques (ligne, colonne ou diagonale) gagne.\n");
    printf("Si les 9 cases sont remplies sans vainqueur, il y a match nul.\n\n");
    printf("Numerotation des cases :\n");
    printf("1 | 2 | 3\n");
    printf("--+---+--\n");
    printf("4 | 5 | 6\n");
    printf("--+---+--\n");
    printf("7 | 8 | 9\n\n");
}
