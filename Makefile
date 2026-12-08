# Compilateur C
CC = gcc

# Options de compilation demandées pour le projet
CFLAGS = -Wall -Wextra -std=c99
CPPFLAGS = -I. -MMD -MP

# Fichiers sources du projet principal
SRC = main.c menu.c interface.c regles.c ia.c partie.c
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)

# Nom de l'exécutable principal
TARGET = morpion

# Programme IA contre IA
IA_VS_IA = tests/ia_vs_ia
IA_VS_IA_SRC = tests/ia_vs_ia.c interface.c regles.c ia.c
IA_VS_IA_OBJ = $(IA_VS_IA_SRC:.c=.o)

.PHONY: all clean run ia_vs_ia

# Compilation complète du jeu
all: $(TARGET)

# Édition des liens : création de l'exécutable principal
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

# Compilation de chaque fichier source en fichier objet
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Lance le jeu après compilation
run: $(TARGET)
	./$(TARGET)

# Compile le programme IA contre IA
ia_vs_ia: $(IA_VS_IA)

$(IA_VS_IA): tests/ia_vs_ia.o interface.o regles.o ia.o
	$(CC) $(CFLAGS) $^ -o $@

tests/ia_vs_ia.o: tests/ia_vs_ia.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Supprime les fichiers générés par la compilation
clean:
	rm -f $(OBJ) $(DEP) $(TARGET)
	rm -f tests/ia_vs_ia.o $(IA_VS_IA)

-include $(DEP)
