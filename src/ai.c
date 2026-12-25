#include "ai.h"

#include <stddef.h>
#include <stdlib.h>

/* Collecte les indices des cases libres. Retourne leur nombre. */
static int collect_empty(const Board *board, int empty[BOARD_CELLS])
{
    int count = 0;
    for (int i = 0; i < BOARD_CELLS; i++) {
        if (board_get(board, i) == CELL_EMPTY) {
            empty[count++] = i;
        }
    }
    return count;
}

static int random_move(const Board *board)
{
    int empty[BOARD_CELLS];
    int count = collect_empty(board, empty);
    if (count == 0) {
        return -1;
    }
    return empty[rand() % count];
}

/*
 * Cherche un coup qui fait gagner `player` immediatement.
 * Sert a la fois a gagner (player = IA) et a bloquer (player = adversaire).
 * Retourne l'index du coup, ou -1 s'il n'en existe pas.
 */
static int find_winning_move(const Board *board, Cell player)
{
    Board copy = *board;
    for (int i = 0; i < BOARD_CELLS; i++) {
        if (copy.cells[i] != CELL_EMPTY) {
            continue;
        }
        copy.cells[i] = player;
        bool wins = board_winner(&copy) == player;
        copy.cells[i] = CELL_EMPTY;
        if (wins) {
            return i;
        }
    }
    return -1;
}

/*
 * Minimax classique avec preference pour les victoires rapides
 * et les defaites tardives (score ajuste par la profondeur).
 * Retourne un score du point de vue de `ai_player`.
 */
static int minimax(Board *board, Cell ai_player, Cell turn, int depth)
{
    Cell winner = board_winner(board);
    if (winner == ai_player) {
        return 10 - depth;
    }
    if (winner == board_opponent(ai_player)) {
        return depth - 10;
    }
    if (board_is_full(board)) {
        return 0;
    }

    bool maximizing = (turn == ai_player);
    int best = maximizing ? -100 : 100;

    for (int i = 0; i < BOARD_CELLS; i++) {
        if (board->cells[i] != CELL_EMPTY) {
            continue;
        }
        board->cells[i] = turn;
        int score = minimax(board, ai_player, board_opponent(turn), depth + 1);
        board->cells[i] = CELL_EMPTY;

        if (maximizing && score > best) {
            best = score;
        } else if (!maximizing && score < best) {
            best = score;
        }
    }
    return best;
}

static int best_move_minimax(const Board *board, Cell ai_player)
{
    Board copy = *board;
    int best_score = -100;
    int best_index = -1;

    for (int i = 0; i < BOARD_CELLS; i++) {
        if (copy.cells[i] != CELL_EMPTY) {
            continue;
        }
        copy.cells[i] = ai_player;
        int score = minimax(&copy, ai_player, board_opponent(ai_player), 0);
        copy.cells[i] = CELL_EMPTY;

        if (score > best_score) {
            best_score = score;
            best_index = i;
        }
    }
    return best_index;
}

int ai_choose_move(const Board *board, Cell ai_player, Difficulty difficulty)
{
    if (board == NULL || board_is_finished(board)) {
        return -1;
    }

    switch (difficulty) {
    case DIFFICULTY_EASY:
        return random_move(board);

    case DIFFICULTY_MEDIUM: {
        int move = find_winning_move(board, ai_player);
        if (move != -1) {
            return move;
        }
        move = find_winning_move(board, board_opponent(ai_player));
        if (move != -1) {
            return move;
        }
        return random_move(board);
    }

    case DIFFICULTY_HARD:
    default:
        return best_move_minimax(board, ai_player);
    }
}

const char *ai_difficulty_name(Difficulty difficulty)
{
    switch (difficulty) {
    case DIFFICULTY_EASY:
        return "facile";
    case DIFFICULTY_MEDIUM:
        return "moyen";
    case DIFFICULTY_HARD:
    default:
        return "difficile";
    }
}
