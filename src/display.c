#include "display.h"

#include <stdio.h>

/* Codes ANSI, emis uniquement si use_color est vrai. */
#define ANSI_RESET "\033[0m"
#define ANSI_BOLD "\033[1m"
#define ANSI_CYAN "\033[36m"
#define ANSI_MAGENTA "\033[35m"
#define ANSI_DIM "\033[2m"

void display_welcome(bool use_color)
{
    if (use_color) {
        printf("%s%s=== Morpion ===%s\n", ANSI_BOLD, ANSI_CYAN, ANSI_RESET);
    } else {
        printf("=== Morpion ===\n");
    }
    printf("Alignez trois symboles (ligne, colonne ou diagonale) pour gagner.\n");
    printf("Les cases sont numerotees de 1 a 9, de gauche a droite,\n");
    printf("de haut en bas. X commence toujours.\n\n");
}

void display_board(const Board *board, bool use_color)
{
    printf("\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf(" ");
        for (int col = 0; col < BOARD_SIZE; col++) {
            int index = row * BOARD_SIZE + col;
            Cell cell = board_get(board, index);

            if (cell == CELL_EMPTY) {
                if (use_color) {
                    printf("%s%d%s", ANSI_DIM, index + 1, ANSI_RESET);
                } else {
                    printf("%d", index + 1);
                }
            } else if (use_color) {
                const char *color = (cell == CELL_X) ? ANSI_CYAN : ANSI_MAGENTA;
                printf("%s%s%c%s", ANSI_BOLD, color,
                       board_cell_char(cell), ANSI_RESET);
            } else {
                printf("%c", board_cell_char(cell));
            }

            if (col < BOARD_SIZE - 1) {
                printf(" | ");
            }
        }
        printf("\n");
        if (row < BOARD_SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

void display_result(const Board *board, bool use_color)
{
    Cell winner = board_winner(board);
    if (winner == CELL_EMPTY) {
        printf("Match nul !\n");
        return;
    }
    if (use_color) {
        const char *color = (winner == CELL_X) ? ANSI_CYAN : ANSI_MAGENTA;
        printf("%s%s%c%s gagne la partie !\n",
               ANSI_BOLD, color, board_cell_char(winner), ANSI_RESET);
    } else {
        printf("%c gagne la partie !\n", board_cell_char(winner));
    }
}

void display_usage(const char *program_name)
{
    printf("Usage : %s [options]\n\n", program_name);
    printf("Options :\n");
    printf("  --help            Affiche cette aide et quitte.\n");
    printf("  --no-color        Desactive les couleurs ANSI.\n");
    printf("  --mode MODE       '2j' (deux joueurs) ou 'ia' (contre l'ordinateur).\n");
    printf("  --difficulty NIV  'facile', 'moyen' ou 'difficile' (mode ia).\n\n");
    printf("Sans option, le mode et la difficulte sont demandes au demarrage.\n");
}
