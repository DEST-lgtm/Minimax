#include "test_util.h"
#include "../interface.h"

/* Teste le module interface : numerotation des cases, validation des coups
   et de la saisie au clavier (stdin est simule avec fournir_entree). */

static void test_case_libre(void)
{
    char g[TAILLE][TAILLE];
    initialiser_grille(g);

    VERIFIER(case_libre(g, 1) && case_libre(g, 5) && case_libre(g, 9), "cases 1, 5 et 9 libres au depart");
    VERIFIER(!case_libre(g, 0), "case 0 refusee");
    VERIFIER(!case_libre(g, 10), "case 10 refusee");
    VERIFIER(!case_libre(g, -3), "case negative refusee");

    jouer_coup(g, 5, JOUEUR_X);
    VERIFIER(!case_libre(g, 5), "case 5 occupee apres un coup");
}

static void test_jouer_coup(void)
{
    char g[TAILLE][TAILLE];
    initialiser_grille(g);

    jouer_coup(g, 1, JOUEUR_X);
    jouer_coup(g, 5, JOUEUR_O);
    jouer_coup(g, 9, JOUEUR_X);
    VERIFIER(g[0][0] == JOUEUR_X, "case 1 = coin haut gauche");
    VERIFIER(g[1][1] == JOUEUR_O, "T01 case 5 = centre (ligne 1, colonne 1)");
    VERIFIER(g[2][2] == JOUEUR_X, "case 9 = coin bas droit");

    jouer_coup(g, 5, JOUEUR_X);
    VERIFIER(g[1][1] == JOUEUR_O, "on n'ecrase pas une case deja occupee");

    jouer_coup(g, 0, JOUEUR_X);
    jouer_coup(g, 10, JOUEUR_X);
    jouer_coup(g, 2, 'Z');
    VERIFIER(g[0][1] == VIDE, "joueur invalide ignore");
}

static void test_saisie(void)
{
    char g[TAILLE][TAILLE];
    char longue[300];
    int i;

    initialiser_grille(g);

    fournir_entree("0\n10\n-3\n7\n");
    VERIFIER(saisir_coup(g) == 7, "T02 saisie : 0, 10 et -3 refuses, puis 7 accepte");

    jouer_coup(g, 5, JOUEUR_X);
    fournir_entree("5\n6\n");
    VERIFIER(saisir_coup(g) == 6, "T03 saisie : case occupee refusee, puis 6 accepte");

    fournir_entree("abc\n#\n\n3\n");
    VERIFIER(saisir_coup(g) == 3, "T04 saisie : 'abc', '#' et Entree seule refuses, puis 3 accepte");

    fournir_entree("5x\n4.5\n 3 \n");
    VERIFIER(saisir_coup(g) == 3, "saisie : '5x' et '4.5' refuses, ' 3 ' (espaces) accepte");

    for (i = 0; i < 150; i++)
        longue[i] = '1';
    longue[150] = '\0';
    strcat(longue, "\n8\n");
    fournir_entree(longue);
    VERIFIER(saisir_coup(g) == 8, "T42 saisie : ligne de 150 caracteres refusee sans polluer la saisie suivante");

    fournir_entree("");
    VERIFIER(saisir_coup(g) == 0, "saisie : fin des entrees (EOF) renvoie 0 sans boucle infinie");
}

int main(void)
{
    test_case_libre();
    test_jouer_coup();
    test_saisie();
    return bilan("test_interface");
}
