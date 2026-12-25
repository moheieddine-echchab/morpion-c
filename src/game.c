#include "game.h"

#include <stddef.h>
#include <stdio.h>

#include "display.h"
#include "input.h"

void game_init(Game *game, GameMode mode, Difficulty difficulty, bool use_color)
{
    if (game == NULL) {
        return;
    }
    board_init(&game->board);
    game->current_player = CELL_X;
    game->mode = mode;
    game->difficulty = difficulty;
    game->use_color = use_color;
}

static bool is_ai_turn(const Game *game)
{
    return game->mode == MODE_VS_AI && game->current_player == CELL_O;
}

/* Demande un coup humain valide (case libre). false si EOF. */
static bool play_human_turn(Game *game)
{
    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Joueur %c, choisissez une case (1-9) : ",
             board_cell_char(game->current_player));

    for (;;) {
        int index = -1;
        if (!input_read_move(prompt, &index)) {
            return false;
        }
        if (board_place(&game->board, index, game->current_player)) {
            return true;
        }
        printf("La case %d est deja occupee, choisissez-en une autre.\n",
               index + 1);
    }
}

static void play_ai_turn(Game *game)
{
    int index = ai_choose_move(&game->board, CELL_O, game->difficulty);
    if (index >= 0) {
        board_place(&game->board, index, CELL_O);
        printf("L'ordinateur (%s) joue en case %d.\n",
               ai_difficulty_name(game->difficulty), index + 1);
    }
}

Cell game_run(Game *game, bool *completed)
{
    if (completed != NULL) {
        *completed = false;
    }
    if (game == NULL) {
        return CELL_EMPTY;
    }

    display_board(&game->board, game->use_color);

    while (!board_is_finished(&game->board)) {
        if (is_ai_turn(game)) {
            play_ai_turn(game);
        } else if (!play_human_turn(game)) {
            printf("\nPartie interrompue.\n");
            return CELL_EMPTY;
        }

        display_board(&game->board, game->use_color);
        game->current_player = board_opponent(game->current_player);
    }

    if (completed != NULL) {
        *completed = true;
    }
    display_result(&game->board, game->use_color);
    return board_winner(&game->board);
}
