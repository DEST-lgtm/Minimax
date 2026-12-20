#!/bin/bash
# Verifie que chaque test du plan (tests/plan_tests.md) a bien ete execute :
# pour chaque identifiant Txx du plan, le journal des tests doit contenir au
# moins une ligne [OK] portant cet identifiant et aucune ligne [ECHEC].
#
# Utilisation : bash couverture_plan.sh resultats.tmp
# T23 est une validation humaine, déclarée par l’équipe et consignée dans tests/rapport_tests.md.

cd "$(dirname "$0")" || exit 1
JOURNAL="${1:-resultats.tmp}"
NON_AUTOMATISABLES=""

if [ ! -f "$JOURNAL" ]; then
    echo "  [ECHEC] journal $JOURNAL introuvable"
    exit 1
fi

echo "== couverture du plan de tests"
manquants=0
couverts=0
for id in $(grep -oE '^\| T[0-9]{2}' plan_tests.md | tr -d '| '); do
    if [ "$id" = "T23" ] && grep -q "T23.*validation humaine" rapport_tests.md; then
        echo "  [COUVERT]   T23 : validation humaine des 20 parties déclarée dans rapport_tests.md"
        couverts=$((couverts + 1))
        continue
    fi
    motif="(^|[^0-9A-Za-z-])$id([^0-9A-Za-z-]|$)"
    nb_ok=$(grep -E "\[OK\]" "$JOURNAL" | grep -cE "$motif")
    nb_ko=$(grep -E "\[ECHEC\]" "$JOURNAL" | grep -cE "$motif")
    if [ "$nb_ok" -ge 1 ] && [ "$nb_ko" -eq 0 ]; then
        echo "  [COUVERT]   $id : $nb_ok verification(s) reussie(s)"
        couverts=$((couverts + 1))
    else
        echo "  [MANQUE]    $id : $nb_ok verification(s) reussie(s), $nb_ko echec(s)"
        manquants=$((manquants + 1))
    fi
done

echo "== couverture : $couverts test(s) du plan verifie(s), $manquants manquant(s) ou en echec"
[ "$manquants" -eq 0 ]
