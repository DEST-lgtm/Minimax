#include <stdlib.h>
#include "test_util.h"
#include "../partie.h"
#include "../interface.h"
#include "../regles.h"

/* Teste le module partie : les deux modes, le comptage des scores, la
   robustesse face aux saisies invalides et a la fin des entrees.
   Les coups du joueur sont fournis par fournir_entree().
   Rappel (EF-12) : l'humain joue X, l'ordinateur joue O. */

static int somme(const int *score)
{
    return score[0] + score[1] + score[2];
}

static void test_deux_joueurs(void)
{
    int score[3];

    /* X gagne : X 1, O 4, X 2, O 5, X 3. On glisse aussi des saisies
       invalides (case deja prise, texte) qui ne doivent pas faire perdre un tour. */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("1\n1\nabc\n4\n2\n5\n3\n");
    partie_a_deux(score);
    VERIFIER(score[0] == 1 && score[1] == 0 && score[2] == 0, "deux joueurs : victoire de X comptee dans score[0]");

    /* O gagne : X 1, O 4, X 2, O 5, X 9, O 6 */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("1\n4\n2\n5\n9\n6\n");
    partie_a_deux(score);
    VERIFIER(score[0] == 0 && score[1] == 1 && score[2] == 0, "deux joueurs : victoire de O comptee dans score[1]");

    /* Nul : X 1, O 2, X 3, O 5, X 8, O 6, X 4, O 7, X 9 */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("1\n2\n3\n5\n8\n6\n4\n7\n9\n");
    partie_a_deux(score);
    VERIFIER(score[0] == 0 && score[1] == 0 && score[2] == 1, "deux joueurs : match nul compte dans score[2]");

    /* T32 : score apres 3 parties (X gagne, O gagne, nul), les compteurs s'ajoutent. */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("1\n4\n2\n5\n3\n");
    partie_a_deux(score);
    fournir_entree("1\n4\n2\n5\n9\n6\n");
    partie_a_deux(score);
    fournir_entree("1\n2\n3\n5\n8\n6\n4\n7\n9\n");
    partie_a_deux(score);
    VERIFIER(score[0] == 1 && score[1] == 1 && score[2] == 1, "T32 score apres 3 parties : 1 victoire X, 1 victoire O, 1 nul");

    /* Fin des entrees en pleine partie : on revient sans planter ni compter. */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("1\n");
    partie_a_deux(score);
    VERIFIER(somme(score) == 0, "deux joueurs : fin des entrees en pleine partie, aucun score ajoute");
}

static void test_ia_expert(void)
{
    int score[3];
    const char *tout = "1\n2\n3\n4\n5\n6\n7\n8\n9\n1\n2\n3\n4\n5\n6\n7\n8\n9\n";

    /* L'humain joue "n'importe comment" (cases dans l'ordre) : l'IA experte ne doit jamais perdre. */
    score[0] = score[1] = score[2] = 0;
    fournir_entree(tout);
    partie_contre_ia(2, 1, score);
    VERIFIER(somme(score) == 1 && score[0] == 0, "expert, humain commence : une partie comptee, humain ne gagne pas");

    score[0] = score[1] = score[2] = 0;
    fournir_entree(tout);
    partie_contre_ia(2, 2, score);
    VERIFIER(somme(score) == 1 && score[0] == 0, "expert, ordinateur commence : une partie comptee, humain ne gagne pas");

    /* Scenario precis : l'humain (X) joue 1, 2, 4 et perd contre l'IA (O) -> score[1]. */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("1\n2\n4\n");
    partie_contre_ia(2, 1, score);
    VERIFIER(score[1] == 1 && somme(score) == 1, "expert : l'IA (O) exploite les erreurs de l'humain (X) et gagne : score[1]");

    /* Fin des entrees en pleine partie : la fonction doit se terminer (pas de boucle
       infinie). Constat : l'ordinateur finit alors la partie seul et compte une victoire. */
    score[0] = score[1] = score[2] = 0;
    fournir_entree("4\n");
    partie_contre_ia(2, 1, score);
    VERIFIER(somme(score) <= 1, "expert : fin des entrees en pleine partie, la fonction se termine (pas de boucle infinie)");
}

static void test_ia_facile(void)
{
    int score[3] = {0, 0, 0};
    int i;
    int parties_ok = 1;
    char entree[200];

    /* Beaucoup de parties au hasard : chacune doit se terminer et compter exactement 1. */
    entree[0] = '\0';
    for (i = 0; i < 4; i++)
        strcat(entree, "1\n2\n3\n4\n5\n6\n7\n8\n9\n");

    for (i = 0; i < 300; i++)
    {
        int avant = somme(score);
        srand((unsigned int)i);
        fournir_entree(entree);
        partie_contre_ia(1, 1 + (i % 2), score);
        if (somme(score) != avant + 1)
            parties_ok = 0;
    }
    VERIFIER(parties_ok, "T41 facile : 300 parties de suite (humain puis ordinateur qui commence), aucune ne plante ni ne boucle");
    fprintf(stderr, "  [info]  facile sur 300 parties : humain %d, IA %d, nuls %d\n", score[0], score[1], score[2]);
    VERIFIER(score[0] > 0 && score[1] > 0, "facile : l'IA aleatoire perd et gagne parfois (elle n'est pas imbattable)");
}

static void test_coup_aleatoire(void)
{
    char g[TAILLE][TAILLE];
    int i, ok = 1, vu[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    initialiser_grille(g);
    srand(42);
    for (i = 0; i < 500; i++)
    {
        int c = coup_aleatoire(g);
        if (c < 1 || c > 9)
            ok = 0;
        else
            vu[c] = 1;
    }
    VERIFIER(ok, "coup_aleatoire : toujours entre 1 et 9 sur grille vide");
    ok = 1;
    for (i = 1; i <= 9; i++)
        if (!vu[i])
            ok = 0;
    VERIFIER(ok, "T27 coup_aleatoire : toutes les cases sortent au moins une fois sur 500 tirages");

    charger(g, "XOXOXOXO ");
    ok = 1;
    for (i = 0; i < 100; i++)
        if (coup_aleatoire(g) != 9)
            ok = 0;
    VERIFIER(ok, "coup_aleatoire : ne choisit que la seule case libre (9)");

    charger(g, "XOXXOOOXX");
    VERIFIER(coup_aleatoire(g) == 0, "coup_aleatoire : renvoie 0 sur grille pleine (pas de boucle infinie)");
}

int main(void)
{
    test_deux_joueurs();
    test_ia_expert();
    test_ia_facile();
    test_coup_aleatoire();
    return bilan("test_partie");
}
