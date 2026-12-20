# Tests du projet Morpion Minimax.
# "make" ici (ou "make test" a la racine) compile les programmes de test avec
# les modules du jeu (tout sauf main.c), les lance, lance ia_vs_ia, lance le
# script de parcours complet sur l'executable ../morpion, puis verifie que
# chaque test du plan (plan_tests.md) a bien ete execute (couverture_plan.sh).

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
MODULES = ../regles.c ../ia.c ../interface.c ../menu.c ../partie.c
TESTS = test_regles test_interface test_ia test_partie

.PHONY: all clean

all: $(TESTS)
	@$(MAKE) --no-print-directory -s -C .. tests/ia_vs_ia
	@rm -f resultats.tmp; status=0; \
	for t in $(TESTS); do \
	    ./$$t > /dev/null 2> $$t.tmp || status=1; \
	    cat $$t.tmp; cat $$t.tmp >> resultats.tmp; rm -f $$t.tmp; \
	done; \
	./ia_vs_ia > ia_vs_ia.tmp || status=1; \
	cat ia_vs_ia.tmp; cat ia_vs_ia.tmp >> resultats.tmp; rm -f ia_vs_ia.tmp; \
	bash ./test_parcours.sh > parcours.tmp 2>&1 || status=1; \
	cat parcours.tmp; cat parcours.tmp >> resultats.tmp; rm -f parcours.tmp; \
	bash ./couverture_plan.sh resultats.tmp || status=1; \
	exit $$status

# Chaque test se lie avec les modules du jeu et l'en-tete commun.
test_%: test_%.c test_util.h $(MODULES)
	$(CC) $(CFLAGS) -I.. $< $(MODULES) -o $@

clean:
	rm -f $(TESTS) ia_vs_ia resultats.tmp *.tmp entree_test.tmp
