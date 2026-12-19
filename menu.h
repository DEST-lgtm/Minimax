#ifndef MENU_H
#define MENU_H

int afficher_menu(void);
int choisir_niveau(void);
int choisir_premier_joueur(void);
void afficher_score(int victoires_joueur, int victoires_ia, int nuls);
void afficher_regles(void);
int proposer_rejouer(void);

#endif /* MENU_H */
