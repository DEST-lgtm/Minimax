#include "test_util.h"
#include "../regles.h"
#include "../interface.h"

/* Teste le module regles : victoires, nul, partie en cours. */

static void test_initialisation(void)
{
    char g[TAILLE][TAILLE];
    int i, j, toutes_vides = 1;

    initialiser_grille(g);
    for (i = 0; i < TAILLE; i++)
        for (j = 0; j < TAILLE; j++)
            if (g[i][j] != VIDE)
                toutes_vides = 0;

    VERIFIER(toutes_vides, "initialiser_grille : les 9 cases sont vides");
    VERIFIER(etat_partie(g) == EN_COURS, "T14 grille vide : partie en cours");
    VERIFIER(!grille_pleine(g), "grille vide : pas pleine");
}

/* Les 8 alignements gagnants, sous forme de 3 numeros de cases (1 a 9). */
static const int lignes[8][3] = {
    {1, 2, 3}, {4, 5, 6}, {7, 8, 9},   /* lignes */
    {1, 4, 7}, {2, 5, 8}, {3, 6, 9},   /* colonnes */
    {1, 5, 9}, {3, 5, 7}               /* diagonales */
};
/* Identifiant du test du cahier des charges (T10 lignes, T11 colonnes, T12 diagonales). */
static const char *ids[8] = { "T10", "T10", "T10", "T11", "T11", "T11", "T12", "T12" };
static const char *noms[8] = {
    "ligne haute", "ligne milieu", "ligne basse",
    "colonne gauche", "colonne milieu", "colonne droite",
    "diagonale \\", "diagonale /"
};

static void test_victoires(void)
{
    int k, c;
    char nom[100];

    for (k = 0; k < 8; k++)
    {
        char joueurs[2] = { JOUEUR_X, JOUEUR_O };
        int etats[2] = { VICTOIRE_X, VICTOIRE_O };

        for (c = 0; c < 2; c++)
        {
            char g[TAILLE][TAILLE];
            char autre = (joueurs[c] == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;
            int m;

            initialiser_grille(g);
            for (m = 0; m < 3; m++)
                jouer_coup(g, lignes[k][m], joueurs[c]);

            sprintf(nom, "%s %s gagne sur la %s", ids[k], joueurs[c] == JOUEUR_X ? "X" : "O", noms[k]);
            VERIFIER(a_gagne(g, joueurs[c]) && !a_gagne(g, autre)
                     && etat_partie(g) == etats[c], nom);
        }
    }
}

static void test_deux_en_ligne_ne_suffit_pas(void)
{
    char g[TAILLE][TAILLE];
    charger(g, "XX       ");
    VERIFIER(!a_gagne(g, JOUEUR_X), "deux X alignes : pas de victoire");
    VERIFIER(etat_partie(g) == EN_COURS, "deux X alignes : partie en cours");
}

static void test_match_nul(void)
{
    char g[TAILLE][TAILLE];
    /* X O X / X O O / O X X : grille pleine, aucun alignement */
    charger(g, "XOXXOOOXX");
    VERIFIER(grille_pleine(g), "T13 grille pleine detectee");
    VERIFIER(!a_gagne(g, JOUEUR_X) && !a_gagne(g, JOUEUR_O), "T13 match nul : personne ne gagne");
    VERIFIER(etat_partie(g) == MATCH_NUL, "T13 etat_partie renvoie MATCH_NUL");
}

static void test_victoire_sur_grille_pleine(void)
{
    char g[TAILLE][TAILLE];
    /* X X X / O O X / O X O : grille pleine mais X a gagne -> pas un nul */
    charger(g, "XXXOOXOXO");
    VERIFIER(grille_pleine(g), "T15 victoire a la 9e case : grille pleine");
    VERIFIER(etat_partie(g) == VICTOIRE_X, "T15 victoire a la 9e case : VICTOIRE_X et non MATCH_NUL");
}

static void test_parties_en_cours(void)
{
    char g[TAILLE][TAILLE];
    charger(g, "X   O    ");
    VERIFIER(etat_partie(g) == EN_COURS, "T14 2 coups joues : en cours");
    charger(g, "XOXOXO O ");
    VERIFIER(etat_partie(g) == EN_COURS, "T14 1 case libre sans gagnant : en cours");
}

static void test_nombre_cases_libres(void)
{
    char g[TAILLE][TAILLE];

    initialiser_grille(g);
    VERIFIER(nombre_cases_libres(g) == 9, "nombre_cases_libres : 9 sur grille vide");
    jouer_coup(g, 5, JOUEUR_X);
    VERIFIER(nombre_cases_libres(g) == 8, "nombre_cases_libres : 8 apres un coup");
    charger(g, "XOXOXO   ");
    VERIFIER(nombre_cases_libres(g) == 3, "nombre_cases_libres : 3 sur une grille a 6 coups");
    charger(g, "XOXXOOOXX");
    VERIFIER(nombre_cases_libres(g) == 0, "nombre_cases_libres : 0 sur grille pleine");
}

static void test_joueur_invalide(void)
{
    char g[TAILLE][TAILLE];
    initialiser_grille(g);
    /* Trois cases vides alignees ne doivent pas compter comme une victoire. */
    VERIFIER(!a_gagne(g, VIDE), "a_gagne(VIDE) renvoie 0 sur grille vide");
    VERIFIER(!a_gagne(g, 'Z'), "a_gagne('Z') renvoie 0");
}

int main(void)
{
    test_initialisation();
    test_victoires();
    test_deux_en_ligne_ne_suffit_pas();
    test_match_nul();
    test_victoire_sur_grille_pleine();
    test_parties_en_cours();
    test_nombre_cases_libres();
    test_joueur_invalide();
    return bilan("test_regles");
}
