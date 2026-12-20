#include <time.h>
#include "test_util.h"
#include "../ia.h"
#include "../regles.h"
#include "../interface.h"

/* Teste le module ia : tests T20 a T26 du plan de tests (le test exhaustif
   "l'IA ne perd jamais" est dans ia_vs_ia.c). */

/* T20 : l'ordinateur peut gagner en un coup, il joue le coup gagnant. */
static void test_prise_de_victoire(void)
{
    char g[TAILLE][TAILLE];

    /* O O _ / X X _ / X _ _ : O gagne en 3 (X menace aussi en 6, mais gagner passe avant). */
    charger(g, "OO XX X  ");
    VERIFIER(meilleur_coup(g, JOUEUR_O, JOUEUR_X) == 3, "T20 IA (O) prend la victoire en 3 plutot que de bloquer");

    /* X _ _ / X O _ / _ O _ : X gagne en 7 (colonne). */
    charger(g, "X  XO  O ");
    VERIFIER(meilleur_coup(g, JOUEUR_X, JOUEUR_O) == 7, "T20 IA (X) complete sa colonne en 7");

    /* X _ _ / O X _ / _ O _ : X gagne en 9 (diagonale). */
    charger(g, "X  OX  O ");
    VERIFIER(meilleur_coup(g, JOUEUR_X, JOUEUR_O) == 9, "T20 IA (X) complete sa diagonale en 9");
}

/* T21 : l'humain menace de gagner en un coup, l'ordinateur bloque. */
static void test_blocage(void)
{
    char g[TAILLE][TAILLE];

    /* X X _ / _ O _ / _ _ _ : O doit bloquer en 3. */
    charger(g, "XX  O    ");
    VERIFIER(meilleur_coup(g, JOUEUR_O, JOUEUR_X) == 3, "T21 IA (O) bloque la ligne haute de X en 3");

    /* X _ _ / X O _ / _ _ _ : O doit bloquer en 7. */
    charger(g, "X  XO    ");
    VERIFIER(meilleur_coup(g, JOUEUR_O, JOUEUR_X) == 7, "T21 IA (O) bloque la colonne gauche de X en 7");

    /* _ _ X / _ _ X / _ O _ : O doit bloquer la colonne droite en 9. */
    charger(g, "  X  X O ");
    VERIFIER(meilleur_coup(g, JOUEUR_O, JOUEUR_X) == 9, "T21 IA (O) bloque la colonne droite de X en 9");
}

/* T22 : l'ordinateur peut creer une double menace, il la cree. */
static void test_double_menace(void)
{
    char g[TAILLE][TAILLE];

    /* _ X _ / X X O / _ O _ : en jouant 9, O menace 3 (colonne 3-6-9) et 7 (ligne 7-8-9).
       C'est le seul coup qui lui garantit la victoire. */
    charger(g, " X XXO O ");
    VERIFIER(meilleur_coup(g, JOUEUR_O, JOUEUR_X) == 9, "T22 IA (O) cree la double menace en 9");

    /* Meme position avec les symboles inverses : l'IA joue X. */
    charger(g, " O OOX X ");
    VERIFIER(meilleur_coup(g, JOUEUR_X, JOUEUR_O) == 9, "T22 IA (X) cree la double menace en 9");
}

static void test_coup_valide(void)
{
    char g[TAILLE][TAILLE];
    int c;
    charger(g, "XOXOXO   ");
    c = meilleur_coup(g, JOUEUR_O, JOUEUR_X);
    VERIFIER(c >= 7 && c <= 9 && case_libre(g, c), "meilleur_coup renvoie une case libre");
}

/* Compte, sans Minimax, toutes les positions atteignables depuis g
   (arret des qu'il y a un gagnant ou une grille pleine). */
static long compter(char g[TAILLE][TAILLE], char joueur)
{
    long n = 1;
    int numero;
    char copie[TAILLE][TAILLE];
    char autre = (joueur == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;

    if (etat_partie(g) != EN_COURS)
        return n;

    for (numero = 1; numero <= TAILLE * TAILLE; numero++)
    {
        if (case_libre(g, numero))
        {
            memcpy(copie, g, sizeof(copie));
            jouer_coup(copie, numero, joueur);
            n += compter(copie, autre);
        }
    }
    return n;
}

/* Lance meilleur_coup() pour O sur la grille donnee ; renvoie le coup et
   remplit le nombre de positions explorees et le temps en millisecondes. */
static int mesurer(char g[TAILLE][TAILLE], long *positions, double *ms)
{
    clock_t debut;
    int coup;

    reinitialiser_compteur();
    debut = clock();
    coup = meilleur_coup(g, JOUEUR_O, JOUEUR_X);
    *ms = 1000.0 * (double)(clock() - debut) / CLOCKS_PER_SEC;
    *positions = positions_explorees();
    return coup;
}

/* T25 : valeurs de reference du cahier des charges (section 8.5), l'ordinateur joue O.
   T26 : temps de reponse inferieur a 1 seconde. */
static void test_valeurs_de_reference(void)
{
    char g[TAILLE][TAILLE];
    long positions;
    double ms;
    int coup;

    reinitialiser_compteur();
    VERIFIER(positions_explorees() == 0, "reinitialiser_compteur remet le compteur a zero");

    initialiser_grille(g);
    coup = mesurer(g, &positions, &ms);
    fprintf(stderr, "  [perf]  grille vide, l'ordinateur commence : %ld positions en %.1f ms (coup %d)\n", positions, ms, coup);
    VERIFIER(positions == 549945 && coup == 1, "T25 grille vide : 549 945 positions, coup 1");
    VERIFIER(ms < 1000.0, "T26 grille vide (cas le plus long) : reponse en moins d'1 seconde");
    VERIFIER(positions == compter(g, JOUEUR_O) - 1, "T25 compteur = comptage independant de l'arbre complet (pas d'elagage)");

    charger(g, "    X    ");
    coup = mesurer(g, &positions, &ms);
    fprintf(stderr, "  [perf]  X au centre : %ld positions en %.1f ms (coup %d)\n", positions, ms, coup);
    VERIFIER(positions == 55504 && coup == 1, "T25 X au centre : 55 504 positions, coup 1");

    charger(g, "X        ");
    coup = mesurer(g, &positions, &ms);
    fprintf(stderr, "  [perf]  X dans un coin : %ld positions en %.1f ms (coup %d)\n", positions, ms, coup);
    VERIFIER(positions == 59704 && coup == 5, "T25 X dans un coin : 59 704 positions, coup 5");

    /* Exemple de la section 2.5 : X O X / O X _ / O X _ -> 2 cases libres (6 et 9). */
    charger(g, "XOXOX OX ");
    coup = mesurer(g, &positions, &ms);
    VERIFIER(positions == 4 && coup == 9, "T25 exemple 2.5 : 4 positions, l'ordinateur joue 9 (et non 6)");
}

int main(void)
{
    test_prise_de_victoire();
    test_blocage();
    test_double_menace();
    test_coup_valide();
    test_valeurs_de_reference();
    return bilan("test_ia");
}
