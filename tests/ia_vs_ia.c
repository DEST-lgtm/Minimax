/*
 * ia_vs_ia.c : test principal du projet (livrable L5, cahier des charges 2.7 et 12.3).
 *
 * Il prouve par le calcul que l'ordinateur ne perd jamais et que le compteur
 * de positions donne les valeurs du cahier des charges :
 *   1. T24 : IA contre IA. On impose chacune des cases comme premier coup du
 *      premier joueur, puis les deux IA jouent seules. Toutes les parties
 *      doivent finir en match nul.
 *   2. T23 (version automatique) : l'IA joue contre tous les adversaires
 *      possibles (chaque case libre est essayee a chaque tour) : elle ne doit
 *      perdre aucune partie, qu'elle joue X ou O, en premier ou en second.
 *   3. T25 : valeurs de reference de la section 8.5 (positions explorees,
 *      coup choisi et note), l'ordinateur jouant O.
 *
 * Le programme affiche [OK] ou [ECHEC] pour chaque verification et renvoie 0
 * si tout est bon, 1 sinon. Pas de saisie, pas de hasard.
 *
 * Compilation (depuis la racine du projet) : make ia_vs_ia
 * ou, a la main :
 *   gcc -Wall -Wextra -std=c99 -I. tests/ia_vs_ia.c interface.c regles.c ia.c -o tests/ia_vs_ia
 */

#include <stdio.h>
#include <string.h>
#include "morpion.h"
#include "ia.h"
#include "regles.h"
#include "interface.h"

#define NB_CASES (TAILLE * TAILLE)

static int echecs = 0;

/* Affiche une ligne de resultat [OK] ou [ECHEC] et compte les echecs. */
static void verifier(int condition, const char *nom)
{
    if (condition)
        printf("  [OK]    %s\n", nom);
    else
    {
        printf("  [ECHEC] %s\n", nom);
        echecs++;
    }
}

/* Remplit la grille depuis une chaine de NB_CASES caracteres ('X', 'O' ou ' '),
   lue ligne par ligne. */
static void charger_grille(char grille[TAILLE][TAILLE], const char *cases)
{
    int i;

    for (i = 0; i < NB_CASES; i++)
        grille[i / TAILLE][i % TAILLE] = cases[i];
}

/* ---------- Partie 1 : IA contre IA (T24) ---------- */

/* Joue une partie complete entre deux IA. Si ouverture vaut 0, la premiere IA
   choisit elle-meme sa premiere case ; sinon sa premiere case est imposee.
   Les cases jouees sont ecrites dans suite ; renvoie l'etat final de la partie. */
static int jouer_ia_contre_ia(int ouverture, int suite[NB_CASES], int *nb_coups)
{
    char grille[TAILLE][TAILLE];
    char joueur = JOUEUR_X;
    int coup;

    initialiser_grille(grille);
    *nb_coups = 0;

    while (etat_partie(grille) == EN_COURS)
    {
        char adversaire = (joueur == JOUEUR_X) ? JOUEUR_O : JOUEUR_X;

        if (*nb_coups == 0 && ouverture != 0)
            coup = ouverture;
        else
            coup = meilleur_coup(grille, joueur, adversaire);

        jouer_coup(grille, coup, joueur);
        suite[(*nb_coups)++] = coup;
        joueur = adversaire;
    }

    return etat_partie(grille);
}

static void test_ia_contre_ia(void)
{
    int ouverture;
    int suite[NB_CASES];
    int nb_coups;
    int nuls = 0;
    int total = 0;
    int i;

    printf("=== T24 : IA contre IA, toutes les ouvertures ===\n");

    for (ouverture = 0; ouverture <= NB_CASES; ouverture++)
    {
        int resultat = jouer_ia_contre_ia(ouverture, suite, &nb_coups);

        if (ouverture == 0)
            printf("Ouverture libre : ");
        else
            printf("Ouverture %d     : ", ouverture);

        for (i = 0; i < nb_coups; i++)
            printf("%d ", suite[i]);

        printf("-> %s\n", resultat == MATCH_NUL ? "match nul" :
                          resultat == VICTOIRE_X ? "VICTOIRE DE X" : "VICTOIRE DE O");

        total++;
        if (resultat == MATCH_NUL)
            nuls++;
    }

    verifier(nuls == total, "T24 IA contre IA : les 9 ouvertures imposees et l'ouverture libre finissent en match nul");
    printf("\n");
}

/* ---------- Partie 2 : l'IA contre tous les adversaires possibles (T23 automatique) ---------- */

static long parties = 0;
static long victoires_ia = 0;
static long nuls = 0;
static long defaites_ia = 0;
static long coups_invalides = 0;

/* Explore toutes les parties possibles : l'IA joue toujours meilleur_coup(),
   l'adversaire essaie chaque case libre. */
static void explorer(char grille[TAILLE][TAILLE], char tour, char ia, char adversaire)
{
    int etat = etat_partie(grille);
    char copie[TAILLE][TAILLE];
    int numero;

    if (etat != EN_COURS)
    {
        parties++;
        if (etat == MATCH_NUL)
            nuls++;
        else if ((etat == VICTOIRE_X && ia == JOUEUR_X) || (etat == VICTOIRE_O && ia == JOUEUR_O))
            victoires_ia++;
        else
            defaites_ia++;
        return;
    }

    if (tour == ia)
    {
        int coup = meilleur_coup(grille, ia, adversaire);

        if (!case_libre(grille, coup))
        {
            coups_invalides++;
            return;
        }
        memcpy(copie, grille, sizeof(copie));
        jouer_coup(copie, coup, ia);
        explorer(copie, adversaire, ia, adversaire);
    }
    else
    {
        for (numero = 1; numero <= NB_CASES; numero++)
        {
            if (case_libre(grille, numero))
            {
                memcpy(copie, grille, sizeof(copie));
                jouer_coup(copie, numero, adversaire);
                explorer(copie, ia, ia, adversaire);
            }
        }
    }
}

/* Lance l'exploration pour une configuration et verifie qu'aucune partie n'est perdue. */
static void tester_configuration(const char *nom, char ia, char adversaire, char premier)
{
    char grille[TAILLE][TAILLE];
    char ligne[120];

    parties = victoires_ia = nuls = defaites_ia = coups_invalides = 0;
    initialiser_grille(grille);
    explorer(grille, premier, ia, adversaire);

    printf("%-28s : %4ld parties, IA gagne %3ld, nuls %3ld, defaites %ld\n",
           nom, parties, victoires_ia, nuls, defaites_ia);

    sprintf(ligne, "T23-auto %s : aucune defaite de l'IA sur %ld parties", nom, parties);
    verifier(defaites_ia == 0 && coups_invalides == 0 && parties > 0, ligne);
}

static void test_ia_ne_perd_jamais(void)
{
    printf("=== T23 (version automatique) : l'IA contre tous les adversaires possibles ===\n");
    tester_configuration("IA = O, humain (X) commence", JOUEUR_O, JOUEUR_X, JOUEUR_X);
    tester_configuration("IA = O, IA commence", JOUEUR_O, JOUEUR_X, JOUEUR_O);
    tester_configuration("IA = X, IA commence", JOUEUR_X, JOUEUR_O, JOUEUR_X);
    tester_configuration("IA = X, adversaire commence", JOUEUR_X, JOUEUR_O, JOUEUR_O);
    printf("\n");
}

/* ---------- Partie 3 : valeurs de reference du compteur (T25) ---------- */

/* Note de la position obtenue quand l'ordinateur joue "coup" (comme dans meilleur_coup). */
static int note_du_coup(char grille[TAILLE][TAILLE], int coup, char ia, char humain)
{
    char copie[TAILLE][TAILLE];

    memcpy(copie, grille, sizeof(copie));
    jouer_coup(copie, coup, ia);
    return minimax(copie, 0, 0, ia, humain);
}

/* Verifie une ligne du tableau de la section 8.5 : positions explorees, coup choisi, note. */
static void verifier_reference(const char *nom, const char *cases,
                               long positions_attendues, int coup_attendu, int note_attendue)
{
    char grille[TAILLE][TAILLE];
    char ligne[160];
    long positions;
    int coup;
    int note;

    charger_grille(grille, cases);
    reinitialiser_compteur();
    coup = meilleur_coup(grille, JOUEUR_O, JOUEUR_X);
    positions = positions_explorees();
    note = note_du_coup(grille, coup, JOUEUR_O, JOUEUR_X);

    printf("%-34s : %7ld positions (attendu %ld), coup %d (attendu %d), note %d (attendue %d)\n",
           nom, positions, positions_attendues, coup, coup_attendu, note, note_attendue);

    sprintf(ligne, "T25 %s", nom);
    verifier(positions == positions_attendues && coup == coup_attendu && note == note_attendue, ligne);
}

static void test_valeurs_de_reference(void)
{
    char grille[TAILLE][TAILLE];

    printf("=== T25 : valeurs de reference du cahier des charges (section 8.5), l'ordinateur joue O ===\n");
    verifier_reference("grille vide, l'ordinateur commence", "         ", 549945, 1, 0);
    verifier_reference("X a joue au centre (case 5)", "    X    ", 55504, 1, 0);
    verifier_reference("X a joue dans un coin (case 1)", "X        ", 59704, 5, 0);
    verifier_reference("exemple 2.5 (cases libres 6 et 9)", "XOXOX OX ", 4, 9, 0);

    /* Exemple 2.5 : la case 6 rejetee vaut -9 (X gagne en 9 a la profondeur 1). */
    charger_grille(grille, "XOXOX OX ");
    verifier(note_du_coup(grille, 6, JOUEUR_O, JOUEUR_X) == -9, "T25 exemple 2.5 : la case 6 (rejetee) vaut -9");
    printf("\n");
}

int main(void)
{
    test_ia_contre_ia();
    test_ia_ne_perd_jamais();
    test_valeurs_de_reference();

    printf("%s\n", echecs == 0 ? "CONCLUSION : l'IA n'a perdu aucune partie et les valeurs de reference sont exactes." :
                                 "CONCLUSION : ECHEC (voir les lignes [ECHEC] ci-dessus).");

    return echecs == 0 ? 0 : 1;
}
