# Compilateur C
CC = gcc

# Options de compilation demandees pour le projet
# (-MMD -MP : genere les fichiers .d pour que make recompile aussi
#  les .c quand un .h est modifie)
CFLAGS = -Wall -Wextra -std=c99
CPPFLAGS = -I. -MMD -MP

# Fichiers sources du projet principal
SRC = main.c menu.c interface.c regles.c ia.c partie.c
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)

# Nom de l'executable principal
TARGET = morpion

# Programme de test IA contre IA (livrable L5)
IA_VS_IA = tests/ia_vs_ia
IA_VS_IA_SRC = tests/ia_vs_ia.c interface.c regles.c ia.c

.PHONY: all clean run test ia_vs_ia

# Compilation complete du jeu
all: $(TARGET)

# Edition des liens : creation de l'executable principal
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

# Compilation de chaque fichier source en fichier objet
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Lance le jeu apres compilation
run: $(TARGET)
	./$(TARGET)

# Compile puis lance le test IA contre IA
ia_vs_ia: $(IA_VS_IA)
	./$(IA_VS_IA)

$(IA_VS_IA): $(IA_VS_IA_SRC) morpion.h ia.h regles.h interface.h
	$(CC) $(CFLAGS) -I. $(IA_VS_IA_SRC) -o $@

# Compile et lance tous les tests (voir le dossier tests/)
test: $(TARGET)
	$(MAKE) -C tests

# Supprime les fichiers generes par la compilation
clean:
	rm -f $(OBJ) $(DEP) $(TARGET) $(IA_VS_IA)
	$(MAKE) -C tests clean

-include $(DEP)
