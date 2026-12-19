#ifndef REGLES_H
#define REGLES_H

#include "morpion.h"

int a_gagne(char grille[TAILLE][TAILLE], char joueur);
int grille_pleine(char grille[TAILLE][TAILLE]);
int etat_partie(char grille[TAILLE][TAILLE]);
int nombre_cases_libres(char grille[TAILLE][TAILLE]);

#endif
