# Morpion (tic-tac-toe) en C11 — Makefile
#
# Cibles :
#   make        Compile le jeu (./morpion)
#   make test   Compile et lance les tests unitaires
#   make run    Compile puis lance le jeu
#   make clean  Supprime les fichiers generes

CC      = gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -Werror -O2
CPPFLAGS += -Iinclude

SRC      := src/board.c src/ai.c src/display.c src/input.c src/game.c src/main.c
OBJ      := $(SRC:.c=.o)
TEST_SRC := tests/test_morpion.c src/board.c src/ai.c
TEST_BIN := tests/test_morpion

.PHONY: all test run clean

all: morpion

morpion: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(TEST_BIN): $(TEST_SRC) include/board.h include/ai.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(TEST_SRC)

test: $(TEST_BIN)
	./$(TEST_BIN)

run: morpion
	./morpion

clean:
	rm -f $(OBJ) morpion $(TEST_BIN)
