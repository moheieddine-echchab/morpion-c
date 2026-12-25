#ifndef MORPION_GAME_H
#define MORPION_GAME_H

#include <stdbool.h>

#include "ai.h"
#include "board.h"

typedef enum {
    MODE_TWO_PLAYERS = 0,  /* Deux humains sur le meme terminal. */
    MODE_VS_AI             /* Un humain (X) contre l'ordinateur (O). */
} GameMode;

typedef struct {
    Board board;
    Cell current_player;
    GameMode mode;
    Difficulty difficulty; /* Ignore en mode deux joueurs. */
    bool use_color;
} Game;

/** Initialise une partie. X commence toujours. */
void game_init(Game *game, GameMode mode, Difficulty difficulty, bool use_color);

/**
 * Joue une partie complete dans le terminal.
 * Retourne le gagnant (CELL_X / CELL_O), CELL_EMPTY pour un match nul,
 * ou CELL_EMPTY si la partie a ete interrompue (EOF) — voir `completed`.
 */
Cell game_run(Game *game, bool *completed);

#endif /* MORPION_GAME_H */
