#ifndef REGLES_H
#define REGLES_H

#include "morpion.h"

/* Valeurs renvoyees par etat_partie() : EN_COURS, VICTOIRE_X, VICTOIRE_O
   et MATCH_NUL, deja definies dans morpion.h (un enum de meme nom
   entrait en conflit avec ces macros). */
typedef int EtatPartie;

/* Fonctions utilisees par le moteur de jeu et l'IA. */
int a_gagne(char grille[TAILLE][TAILLE], char joueur);
int grille_pleine(char grille[TAILLE][TAILLE]);
EtatPartie etat_partie(char grille[TAILLE][TAILLE]);

#endif
