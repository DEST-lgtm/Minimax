#ifndef INTERFACE_H
#define INTERFACE_H

#include "morpion.h"

void initialiser_grille(char grille[TAILLE][TAILLE]);
void afficher_grille(char grille[TAILLE][TAILLE]);
int saisir_coup(char grille[TAILLE][TAILLE]);
int case_libre(char grille[TAILLE][TAILLE], int numero);
void jouer_coup(char grille[TAILLE][TAILLE], int numero, char joueur);

#endif
