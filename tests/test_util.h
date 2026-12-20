#ifndef TEST_UTIL_H
#define TEST_UTIL_H

/* Petit outil commun aux programmes de test.
   Les resultats sont ecrits sur stderr : stdout est reserve au bruit
   des fonctions du jeu (grilles, invites...) qu'on jette dans le Makefile. */

#include <stdio.h>
#include <string.h>
#include "../morpion.h"

static int tests_total = 0;
static int tests_echoues = 0;

#define VERIFIER(condition, nom)                                            \
    do {                                                                    \
        tests_total++;                                                      \
        if (condition) {                                                    \
            fprintf(stderr, "  [OK]    %s\n", nom);                         \
        } else {                                                            \
            tests_echoues++;                                                \
            fprintf(stderr, "  [ECHEC] %s (ligne %d)\n", nom, __LINE__);    \
        }                                                                   \
    } while (0)

/* Remplit la grille depuis une chaine de 9 caracteres ('X', 'O' ou ' '),
   lue ligne par ligne : "XO X  O  " donne X O _ / X _ _ / O _ _ */
static inline void charger(char grille[TAILLE][TAILLE], const char *neuf)
{
    int i;
    for (i = 0; i < TAILLE * TAILLE; i++)
        grille[i / TAILLE][i % TAILLE] = neuf[i];
}

/* Fait lire a stdin le texte donne (simule un joueur qui tape au clavier). */
static inline void fournir_entree(const char *texte)
{
    FILE *f = fopen("entree_test.tmp", "w");
    if (f != NULL) {
        fputs(texte, f);
        fclose(f);
    }
    if (freopen("entree_test.tmp", "r", stdin) == NULL)
        fprintf(stderr, "  [ERREUR] impossible de rediriger stdin\n");
}

/* Affiche le bilan de la suite et renvoie le code de sortie du programme. */
static inline int bilan(const char *suite)
{
    fprintf(stderr, "== %s : %d test(s), %d echec(s)\n",
            suite, tests_total, tests_echoues);
    remove("entree_test.tmp");
    return tests_echoues == 0 ? 0 : 1;
}

#endif
