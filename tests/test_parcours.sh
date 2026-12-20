#!/bin/bash
# Tests de parcours : on lance le vrai executable ../morpion en lui envoyant
# des saisies au clavier simulees, puis on regarde ce qu'il affiche.
# "timeout" protege contre une boucle infinie (un test qui bloque = un echec).
# Les identifiants (T05, T30...) sont ceux du plan de tests (tests/plan_tests.md).

cd "$(dirname "$0")" || exit 1
EXE=../morpion

total=0
echecs=0

# Les symboles sont affiches en couleur (codes ANSI) : on enleve ces codes de la
# sortie avant de la comparer, pour ne tester que le texte visible.
ESC=$(printf '\033')

# lancer "<saisies>" [delai] : renvoie la sortie du jeu ($SORTIE) et le code retour ($CODE)
lancer() {
    local brut
    brut=$(printf "$1" | timeout "${2:-10}" "$EXE" 2>&1; echo "CODE=$?")
    CODE=${brut##*CODE=}
    SORTIE=$(printf '%s' "${brut%CODE=*}" | sed "s/${ESC}\[[0-9;]*m//g")
}

ok()    { total=$((total + 1)); echo "  [OK]    $1"; }
echec() { total=$((total + 1)); echecs=$((echecs + 1)); echo "  [ECHEC] $1 ($2)"; }

# verifier "<nom>" "<texte attendu>" : OK si le texte est dans la sortie
verifier() {
    if printf '%s' "$SORTIE" | grep -qF -- "$2"; then ok "$1"; else echec "$1" "texte introuvable : $2"; fi
}

# nombre d'occurrences d'un texte dans la sortie
occurrences() {
    printf '%s\n' "$SORTIE" | grep -oF -- "$1" | wc -l
}

# verifier_nb "<nom>" "<texte>" <minimum>
verifier_nb() {
    local n
    n=$(occurrences "$2")
    if [ "$n" -ge "$3" ]; then ok "$1"; else echec "$1" "$n occurrence(s) de '$2', $3 attendue(s)"; fi
}

# code_retour "<nom>" <attendu>
code_retour() {
    if [ "$CODE" -eq "$2" ]; then ok "$1"; else echec "$1" "code $CODE au lieu de $2"; fi
}

if [ ! -x "$EXE" ]; then
    echo "  [ECHEC] executable $EXE introuvable : lancer 'make' a la racine d'abord"
    exit 1
fi

# Parties scriptees (coups alternes X, O, X, O...) utilisees plusieurs fois.
X_GAGNE="1\n4\n2\n5\n3\n"               # X aligne 1-2-3
O_GAGNE="1\n4\n2\n5\n9\n6\n"            # O aligne 4-5-6
NUL="1\n2\n3\n5\n8\n6\n4\n7\n9\n"        # grille pleine sans alignement

echo "== test_parcours : T40 compilation sans avertissement"
avertissements=$(for f in main menu interface regles ia partie; do
    gcc -Wall -Wextra -std=c99 -I.. -c ../$f.c -o /dev/null 2>&1
done)
total=$((total + 1))
if [ -z "$avertissements" ]; then
    echo "  [OK]    T40 gcc -Wall -Wextra -std=c99 : 0 avertissement, 0 erreur sur les 6 .c"
else
    echecs=$((echecs + 1)); echo "  [ECHEC] T40 compilation : $avertissements"
fi

echo "== test_parcours : menu (EF-01, EF-02, EF-04, T30, T33)"
lancer "4\n"
verifier "EF-01 menu : option 1" "1. Jouer contre l'ordinateur"
verifier "EF-01 menu : option 2" "2. Jouer a deux"
verifier "EF-01 menu : option 3" "3. Voir les regles"
verifier "EF-01 menu : option 4" "4. Quitter"
verifier "T33 quitter : message d'au revoir" "a bientot"
code_retour "T33 quitter : code de sortie 0" 0

lancer "abc\n0\n5\n\n4\n"
verifier "T30 menu : message d'erreur sur saisie invalide" "Veuillez entrer un choix entre 1 et 4"
verifier_nb "T30 menu : le menu est reaffiche apres chaque erreur (1 + 4 erreurs)" "1. Jouer contre l'ordinateur" 5
verifier "T30 menu : on peut quand meme quitter ensuite" "a bientot"

lancer "3\n4\n"
verifier "EF-04 regles : titre" "REGLES DU MORPION"
verifier "EF-04 regles : numerotation des cases de 1 a 9" "Numerotation des cases"
verifier "EF-04 regles : grille numerotee" "7 | 8 | 9"
verifier "EF-04 regles : meme separateur que la grille du jeu" "--+---+--"

echo "== test_parcours : affichage de la grille (T05)"
lancer "2\n"
verifier "T05 grille vide : ligne 1-2-3" "1 | 2 | 3"
verifier "T05 grille vide : ligne 4-5-6" "4 | 5 | 6"
verifier "T05 grille vide : ligne 7-8-9" "7 | 8 | 9"
lignes_grille=$(printf '%s\n' "$SORTIE" | grep -xE '[1-9XO] \| [1-9XO] \| [1-9XO]|--\+---\+--')
nb_lignes=$(printf '%s\n' "$lignes_grille" | grep -c .)
largeurs=$(printf '%s\n' "$lignes_grille" | awk '{print length($0)}' | sort -u | wc -l)
total=$((total + 1))
if [ "$nb_lignes" -ge 4 ] && [ "$largeurs" -eq 1 ]; then echo "  [OK]    T05 grille vide : $nb_lignes lignes reconnues, toutes de la meme largeur (alignees)"
else echecs=$((echecs + 1)); echo "  [ECHEC] T05 grille : $nb_lignes ligne(s) reconnue(s), $largeurs largeur(s) differente(s)"; fi

echo "== test_parcours : deux joueurs, resultat annonce (EF-32), score (EF-50, EF-51)"
lancer "2\n${X_GAGNE}2\n4\n"
verifier "EF-32 X gagne : resultat annonce" "Victoire de X !"
verifier "EF-50 X gagne : score 1-0-0" "Joueur (X) : 1 | Ordinateur / J2 (O) : 0 | Matchs nuls : 0"

lancer "2\n${O_GAGNE}2\n4\n"
verifier "EF-32 O gagne : resultat annonce" "Victoire de O !"
verifier "EF-50 O gagne : score 0-1-0" "Joueur (X) : 0 | Ordinateur / J2 (O) : 1 | Matchs nuls : 0"

lancer "2\n${NUL}2\n4\n"
verifier "EF-32 nul : resultat annonce" "Match nul !"
verifier "EF-50 nul : score 0-0-1" "Joueur (X) : 0 | Ordinateur / J2 (O) : 0 | Matchs nuls : 1"

echo "== test_parcours : rejouer (EF-03, T31) et score apres 3 parties (T32)"
lancer "2\n${X_GAGNE}1\n${O_GAGNE}1\n${NUL}2\n4\n"
verifier "EF-03 le programme propose de rejouer ou de revenir au menu" "Rejouer (1) ou revenir au menu (2)"
verifier_nb "T31 rejouer : une grille vide est recreee a chaque partie (3 grilles de depart)" "1 | 2 | 3" 3
verifier "T32 score apres 3 parties : 1 victoire X, 1 victoire O, 1 nul" "Joueur (X) : 1 | Ordinateur / J2 (O) : 1 | Matchs nuls : 1"

lancer "2\n${X_GAGNE}x\n0\n3\n2\n4\n"
verifier "EF-03 reponse invalide a 'Rejouer' refusee" "Veuillez entrer un choix entre 1 et 2"
verifier "EF-03 le programme revient ensuite au menu puis quitte" "a bientot"

echo "== test_parcours : validation des coups en jeu (EF-21, EF-22, EF-23)"
lancer "2\n1\n1\nabc\n0\n10\n4\n2\n5\n3\n2\n4\n"
verifier "EF-22 case deja occupee refusee" "Cette case est deja occupee"
verifier "EF-23 saisie non numerique refusee" "Saisie invalide"
verifier "EF-21 case hors grille refusee" "Le numero doit etre compris entre 1 et 9"
verifier "la partie continue apres les erreurs : X gagne" "Victoire de X !"

echo "== test_parcours : T42 saisies de plus de 100 caracteres"
LONG=$(head -c 300 /dev/zero | tr '\0' 'A')
lancer "${LONG}\n4\n"
verifier "T42 saisie de 300 caracteres dans le menu : refusee" "Saisie invalide"
code_retour "T42 menu : aucun plantage (code 0)" 0
lancer "2\n${LONG}\n${X_GAGNE}2\n4\n"
verifier "T42 saisie de 300 caracteres en jeu : refusee" "Saisie trop longue"
verifier "T42 en jeu : la partie continue normalement ensuite" "Victoire de X !"

echo "== test_parcours : contre l'ordinateur (EF-12, EF-40, EF-42, EF-43, EF-44)"
# Niveau 2 = expert ; premier joueur 1 = humain, 2 = ordinateur. L'humain est toujours X.
lancer "1\n2\n1\n5\n"
verifier "EF-12 l'humain joue X (case 5 au centre)" "4 | X | 6"
verifier "EF-44 T25 X au centre : l'ordinateur joue en 1, 55504 positions (valeur de reference)" "L'ordinateur joue en 1. Positions explorees : 55504"

lancer "1\n2\n1\n1\n"
verifier "T25 X dans un coin : l'ordinateur joue en 5, 59704 positions (valeur de reference)" "L'ordinateur joue en 5. Positions explorees : 59704"

lancer "1\n2\n2\n"
verifier "EF-43 l'ordinateur commence : joue en 1, 549945 positions (valeur de reference)" "L'ordinateur joue en 1. Positions explorees : 549945"
verifier "EF-12 l'ordinateur joue O" "O | 2 | 3"

lancer "1\n2\n1\n1\n2\n4\n2\n4\n"
verifier "EF-40 expert, humain commence, joue mal : l'ordinateur gagne" "Victoire de O !"
verifier "EF-40 score 0-1-0" "Joueur (X) : 0 | Ordinateur / J2 (O) : 1 | Matchs nuls : 0"

lancer "1\n2\n1\n5\n2\n3\n4\n2\n4\n"
verifier "EF-40 expert, humain commence au centre : l'ordinateur gagne" "Victoire de O !"

lancer "1\n2\n2\n2\n3\n2\n4\n"
verifier "EF-40 expert, l'ordinateur commence : l'humain ne gagne pas" "Joueur (X) : 0 | Ordinateur / J2 (O) : 1"

lancer "1\n9\n2\n7\n1\n4\n"
verifier "EF-42 niveau invalide (9) refuse" "Veuillez entrer un choix entre 1 et 2"
verifier "EF-43 premier joueur invalide (7) refuse" "Veuillez entrer un choix entre 1 et 3"

lancer "1\n2\n3\n"
verifier "EF-43 choix 'hasard' : tirage au sort annonce" "Tirage au sort"

echo "== test_parcours : T27 niveau facile (les coups varient d'une partie a l'autre)"
# On lance 6 parties ou l'ordinateur commence, a 1 seconde d'intervalle (la graine
# dépend de l'heure) : le premier coup ne doit pas etre toujours le meme.
coups=""
for i in 1 2 3 4 5 6; do
    lancer "1\n1\n2\n"
    coups="$coups $(printf '%s' "$SORTIE" | grep -oE "joue en [0-9]+" | head -1 | grep -oE "[0-9]+$")"
    sleep 1
done
distincts=$(printf '%s\n' $coups | sort -u | wc -l)
total=$((total + 1))
if [ "$distincts" -ge 2 ]; then echo "  [OK]    T27 facile : premiers coups de l'ordinateur sur 6 parties :$coups ($distincts valeurs differentes)"
else echecs=$((echecs + 1)); echo "  [ECHEC] T27 facile : toujours le meme coup :$coups"; fi
verifier "EF-44 niveau facile : pas de compteur de positions (reserve a l'expert)" "L'ordinateur joue en"
if printf '%s' "$SORTIE" | grep -qF "Positions explorees"; then echec "niveau facile n'affiche pas le compteur" "compteur affiche"; else ok "niveau facile n'affiche pas le compteur de positions"; fi

echo "== test_parcours : fin des entrees (pas de boucle infinie)"
lancer ""
verifier "EOF au menu : fermeture propre" "Fin des entrees"
code_retour "EOF au menu : code 0 (pas de timeout)" 0

lancer "2\n1\n"
verifier "EOF en pleine partie a deux : fermeture propre" "Fin des entrees"
code_retour "EOF en pleine partie a deux : code 0" 0

lancer "1\n1\n1\n"
verifier "EOF en pleine partie facile : fermeture propre" "Fin des entrees"
code_retour "EOF en pleine partie facile : code 0" 0

echo "== test_parcours : T41 50 parties consecutives"
# 25 parties ou X gagne et 25 nulles, enchainees avec l'option "rejouer", sans quitter le programme.
saisies="2\n"
for i in $(seq 1 25); do
    saisies="${saisies}${X_GAGNE}1\n${NUL}1\n"
done
saisies="${saisies}2\n4\n"
lancer "$saisies" 60
code_retour "T41 50 parties consecutives : aucun plantage, code 0" 0
verifier "T41 50 parties consecutives : score final 25 victoires X, 25 nuls" "Joueur (X) : 25 | Ordinateur / J2 (O) : 0 | Matchs nuls : 25"

echo "== test_parcours : robustesse (le programme ne plante sur aucune saisie, meme absurde)"
# 100 entrees d'octets quelconques et 100 entrees de chiffres/retours a la ligne (qui jouent de vraies parties).
# Un plantage donne un code >= 128, une boucle infinie donne 124 (timeout).
plantages=0
for i in $(seq 1 100); do
    head -c 3000 /dev/urandom | timeout 10 "$EXE" > /dev/null 2>&1
    [ $? -eq 0 ] || plantages=$((plantages + 1))
done
total=$((total + 1))
if [ "$plantages" -eq 0 ]; then echo "  [OK]    100 entrees d'octets aleatoires : aucun plantage, aucune boucle infinie"
else echecs=$((echecs + 1)); echo "  [ECHEC] octets aleatoires : $plantages plantage(s) ou blocage(s)"; fi

plantages=0
for i in $(seq 1 100); do
    tr -dc '0-9\n' < /dev/urandom | head -c 3000 | timeout 10 "$EXE" > /dev/null 2>&1
    [ $? -eq 0 ] || plantages=$((plantages + 1))
done
total=$((total + 1))
if [ "$plantages" -eq 0 ]; then echo "  [OK]    100 entrees de chiffres aleatoires (vraies parties) : aucun plantage, aucune boucle infinie"
else echecs=$((echecs + 1)); echo "  [ECHEC] chiffres aleatoires : $plantages plantage(s) ou blocage(s)"; fi

echo "== test_parcours : $total test(s), $echecs echec(s)"
[ "$echecs" -eq 0 ]
