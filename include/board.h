#ifndef MORPION_BOARD_H
#define MORPION_BOARD_H

#include <stdbool.h>

#define BOARD_SIZE 3
#define BOARD_CELLS (BOARD_SIZE * BOARD_SIZE)

typedef enum {
    CELL_EMPTY = 0,
    CELL_X,
    CELL_O
} Cell;

typedef struct {
    Cell cells[BOARD_CELLS];
} Board;

/** Initialise un plateau vide. */
void board_init(Board *board);

/** Retourne la cellule a l'index 0..8, ou CELL_EMPTY si hors limites. */
Cell board_get(const Board *board, int index);

/**
 * Place un symbole si la case est libre et l'index valide.
 * Retourne true en cas de succes, false sinon (plateau inchange).
 */
bool board_place(Board *board, int index, Cell player);

/** Retire le symbole d'une case (utile pour la recherche de l'IA). */
void board_clear(Board *board, int index);

/** true si toutes les cases sont occupees. */
bool board_is_full(const Board *board);

/** Nombre de cases libres. */
int board_count_empty(const Board *board);

/**
 * Retourne CELL_X ou CELL_O si ce joueur a aligne trois symboles
 * (ligne, colonne ou diagonale), CELL_EMPTY sinon.
 */
Cell board_winner(const Board *board);

/** true si la partie est terminee (victoire ou plateau plein). */
bool board_is_finished(const Board *board);

/** Symbole adverse : X -> O, O -> X, EMPTY -> EMPTY. */
Cell board_opponent(Cell player);

/** Caractere d'affichage : 'X', 'O' ou ' ' pour une case vide. */
char board_cell_char(Cell cell);

#endif /* MORPION_BOARD_H */
