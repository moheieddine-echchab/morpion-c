#include "board.h"

#include <stddef.h>

/* Les 8 alignements gagnants, en indices de cases 0..8. */
static const int WINNING_LINES[8][BOARD_SIZE] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, /* Lignes. */
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, /* Colonnes. */
    {0, 4, 8}, {2, 4, 6}             /* Diagonales. */
};

void board_init(Board *board)
{
    if (board == NULL) {
        return;
    }
    for (int i = 0; i < BOARD_CELLS; i++) {
        board->cells[i] = CELL_EMPTY;
    }
}

Cell board_get(const Board *board, int index)
{
    if (board == NULL || index < 0 || index >= BOARD_CELLS) {
        return CELL_EMPTY;
    }
    return board->cells[index];
}

bool board_place(Board *board, int index, Cell player)
{
    if (board == NULL || index < 0 || index >= BOARD_CELLS) {
        return false;
    }
    if (player != CELL_X && player != CELL_O) {
        return false;
    }
    if (board->cells[index] != CELL_EMPTY) {
        return false;
    }
    board->cells[index] = player;
    return true;
}

void board_clear(Board *board, int index)
{
    if (board == NULL || index < 0 || index >= BOARD_CELLS) {
        return;
    }
    board->cells[index] = CELL_EMPTY;
}

bool board_is_full(const Board *board)
{
    return board_count_empty(board) == 0;
}

int board_count_empty(const Board *board)
{
    if (board == NULL) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < BOARD_CELLS; i++) {
        if (board->cells[i] == CELL_EMPTY) {
            count++;
        }
    }
    return count;
}

Cell board_winner(const Board *board)
{
    if (board == NULL) {
        return CELL_EMPTY;
    }
    for (int line = 0; line < 8; line++) {
        Cell first = board->cells[WINNING_LINES[line][0]];
        if (first == CELL_EMPTY) {
            continue;
        }
        if (first == board->cells[WINNING_LINES[line][1]] &&
            first == board->cells[WINNING_LINES[line][2]]) {
            return first;
        }
    }
    return CELL_EMPTY;
}

bool board_is_finished(const Board *board)
{
    return board_winner(board) != CELL_EMPTY || board_is_full(board);
}

Cell board_opponent(Cell player)
{
    if (player == CELL_X) {
        return CELL_O;
    }
    if (player == CELL_O) {
        return CELL_X;
    }
    return CELL_EMPTY;
}

char board_cell_char(Cell cell)
{
    switch (cell) {
    case CELL_X:
        return 'X';
    case CELL_O:
        return 'O';
    case CELL_EMPTY:
    default:
        return ' ';
    }
}
