/*
 * Tests unitaires du morpion : plateau, detection de victoire et IA.
 * Compile et lance par `make test`. Code de sortie non nul si un test echoue.
 */

#include <stdio.h>
#include <stdlib.h>

#include "ai.h"
#include "board.h"

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        tests_run++;                                                         \
        if (!(condition)) {                                                  \
            tests_failed++;                                                  \
            printf("ECHEC %s:%d : %s\n", __FILE__, __LINE__, #condition);    \
        }                                                                    \
    } while (0)

/* Construit un plateau depuis 9 caracteres : 'X', 'O' ou '.' (vide). */
static Board board_from(const char *text)
{
    Board board;
    board_init(&board);
    for (int i = 0; i < BOARD_CELLS; i++) {
        if (text[i] == 'X') {
            board.cells[i] = CELL_X;
        } else if (text[i] == 'O') {
            board.cells[i] = CELL_O;
        }
    }
    return board;
}

static void test_board_basics(void)
{
    Board board;
    board_init(&board);
    CHECK(board_count_empty(&board) == 9);
    CHECK(!board_is_full(&board));
    CHECK(board_winner(&board) == CELL_EMPTY);
    CHECK(!board_is_finished(&board));

    CHECK(board_place(&board, 4, CELL_X));
    CHECK(board_get(&board, 4) == CELL_X);
    CHECK(board_count_empty(&board) == 8);

    /* Case occupee, index invalide, joueur invalide : refuses. */
    CHECK(!board_place(&board, 4, CELL_O));
    CHECK(!board_place(&board, -1, CELL_O));
    CHECK(!board_place(&board, 9, CELL_O));
    CHECK(!board_place(&board, 0, CELL_EMPTY));
    CHECK(board_get(&board, 4) == CELL_X);

    board_clear(&board, 4);
    CHECK(board_get(&board, 4) == CELL_EMPTY);

    CHECK(board_opponent(CELL_X) == CELL_O);
    CHECK(board_opponent(CELL_O) == CELL_X);
    CHECK(board_cell_char(CELL_X) == 'X');
    CHECK(board_cell_char(CELL_O) == 'O');
}

static void test_wins(void)
{
    /* Lignes, colonnes, diagonales. */
    Board row = board_from("XXX......");
    CHECK(board_winner(&row) == CELL_X);

    Board col = board_from("O..O..O..");
    CHECK(board_winner(&col) == CELL_O);

    Board diag = board_from("X...X...X");
    CHECK(board_winner(&diag) == CELL_X);

    Board anti_diag = board_from("..O.O.O..");
    CHECK(board_winner(&anti_diag) == CELL_O);

    /* Deux alignes ne suffisent pas. */
    Board almost = board_from("XX.OO....");
    CHECK(board_winner(&almost) == CELL_EMPTY);
    CHECK(!board_is_finished(&almost));

    /* Plateau plein sans gagnant : match nul. */
    Board draw = board_from("XOXXOOOXX");
    CHECK(board_is_full(&draw));
    CHECK(board_winner(&draw) == CELL_EMPTY);
    CHECK(board_is_finished(&draw));
}

static void test_ai_medium(void)
{
    srand(42);

    /* L'IA prend le coup gagnant. */
    Board win = board_from("OO.XX....");
    CHECK(ai_choose_move(&win, CELL_O, DIFFICULTY_MEDIUM) == 2);

    /* L'IA bloque la menace adverse. */
    Board block = board_from("XX.O.....");
    CHECK(ai_choose_move(&block, CELL_O, DIFFICULTY_MEDIUM) == 2);

    /* Niveau facile : coup toujours valide. */
    Board empty = board_from(".........");
    int move = ai_choose_move(&empty, CELL_O, DIFFICULTY_EASY);
    CHECK(move >= 0 && move < BOARD_CELLS);
    CHECK(board_get(&empty, move) == CELL_EMPTY);
}

static void test_ai_hard(void)
{
    /* Coup gagnant immediat. */
    Board win = board_from("OO.XX....");
    CHECK(ai_choose_move(&win, CELL_O, DIFFICULTY_HARD) == 2);

    /* Blocage obligatoire. */
    Board block = board_from("XX.O.....");
    CHECK(ai_choose_move(&block, CELL_O, DIFFICULTY_HARD) == 2);

    /* Aucun coup sur une partie terminee. */
    Board finished = board_from("XXXOO....");
    CHECK(ai_choose_move(&finished, CELL_O, DIFFICULTY_HARD) == -1);

    /*
     * Propriete cle du minimax : en jouant tous les coups possibles de X
     * contre l'IA difficile (O), X ne doit jamais gagner.
     * Exploration exhaustive de l'arbre de jeu.
     */
    /* Verification recursive via une fonction auxiliaire ci-dessous. */
    extern int x_wins_against_hard_ai(Board *board, Cell turn);
    Board start;
    board_init(&start);
    CHECK(x_wins_against_hard_ai(&start, CELL_X) == 0);
}

/* Compte les parties ou X gagne contre l'IA difficile, tous coups explores. */
int x_wins_against_hard_ai(Board *board, Cell turn)
{
    Cell winner = board_winner(board);
    if (winner == CELL_X) {
        return 1;
    }
    if (winner == CELL_O || board_is_full(board)) {
        return 0;
    }

    if (turn == CELL_O) {
        int move = ai_choose_move(board, CELL_O, DIFFICULTY_HARD);
        board_place(board, move, CELL_O);
        int result = x_wins_against_hard_ai(board, CELL_X);
        board_clear(board, move);
        return result;
    }

    int total = 0;
    for (int i = 0; i < BOARD_CELLS; i++) {
        if (board->cells[i] != CELL_EMPTY) {
            continue;
        }
        board_place(board, i, CELL_X);
        total += x_wins_against_hard_ai(board, CELL_O);
        board_clear(board, i);
    }
    return total;
}

int main(void)
{
    test_board_basics();
    test_wins();
    test_ai_medium();
    test_ai_hard();

    printf("%d tests, %d echec(s)\n", tests_run, tests_failed);
    if (tests_failed != 0) {
        return EXIT_FAILURE;
    }
    printf("Tous les tests passent.\n");
    return EXIT_SUCCESS;
}
