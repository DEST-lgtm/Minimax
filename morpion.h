#ifndef MORPION_H
#define MORPION_H

#define TAILLE 3
#define VIDE ' '
#define JOUEUR_X 'X'
#define JOUEUR_O 'O'

#define EN_COURS 0
#define VICTOIRE_X 1
#define VICTOIRE_O 2
#define MATCH_NUL 3

void initialiser_grille(char grille[TAILLE][TAILLE]);
void afficher_grille(char grille[TAILLE][TAILLE]);
int saisir_coup(char grille[TAILLE][TAILLE]);
int case_libre(char grille[TAILLE][TAILLE], int numero);
void jouer_coup(char grille[TAILLE][TAILLE], int numero, char joueur);

#endif
