#ifndef IA_H
#define IA_H

#include "morpion.h"

int minimax(char grille[TAILLE][TAILLE], int profondeur, int est_max, char ia, char humain);
int meilleur_coup(char grille[TAILLE][TAILLE], char ia, char humain);
long positions_explorees(void);
void reinitialiser_compteur(void);

#endif
