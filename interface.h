#ifndef INTERFACE_H
#define INTERFACE_H

#include "morpion.h"

/* Couleurs ANSI du terminal (compatibles avec les terminaux modernes Windows/Linux). */
#define COULEUR_ROUGE  "\x1b[31m"
#define COULEUR_BLEU   "\x1b[34m"
#define COULEUR_JAUNE  "\x1b[33m"
#define COULEUR_VERT   "\x1b[32m"
#define COULEUR_RESET  "\x1b[0m"

void initialiser_grille(char grille[TAILLE][TAILLE]);
void afficher_grille(char grille[TAILLE][TAILLE]);
int saisir_coup(char grille[TAILLE][TAILLE]);
int case_libre(char grille[TAILLE][TAILLE], int numero);
void jouer_coup(char grille[TAILLE][TAILLE], int numero, char joueur);

#endif
