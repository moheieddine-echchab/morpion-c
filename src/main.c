/*
 * Morpion (tic-tac-toe) en C11, dans le terminal.
 *
 * Modes : deux joueurs, ou contre l'ordinateur avec trois niveaux
 * de difficulte (facile, moyen, difficile/minimax).
 * Voir README.md pour la compilation et l'utilisation.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "ai.h"
#include "display.h"
#include "game.h"
#include "input.h"

typedef struct {
    bool use_color;
    bool mode_set;
    GameMode mode;
    bool difficulty_set;
    Difficulty difficulty;
} Options;

static bool parse_difficulty(const char *text, Difficulty *out)
{
    if (strcmp(text, "facile") == 0 || strcmp(text, "easy") == 0) {
        *out = DIFFICULTY_EASY;
    } else if (strcmp(text, "moyen") == 0 || strcmp(text, "medium") == 0) {
        *out = DIFFICULTY_MEDIUM;
    } else if (strcmp(text, "difficile") == 0 || strcmp(text, "hard") == 0) {
        *out = DIFFICULTY_HARD;
    } else {
        return false;
    }
    return true;
}

/* Retourne 0 si OK, 1 si --help (sortie normale), -1 en cas d'erreur. */
static int parse_args(int argc, char **argv, Options *options)
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            display_usage(argv[0]);
            return 1;
        }
        if (strcmp(argv[i], "--no-color") == 0) {
            options->use_color = false;
        } else if (strcmp(argv[i], "--mode") == 0 && i + 1 < argc) {
            const char *value = argv[++i];
            if (strcmp(value, "2j") == 0) {
                options->mode = MODE_TWO_PLAYERS;
            } else if (strcmp(value, "ia") == 0) {
                options->mode = MODE_VS_AI;
            } else {
                fprintf(stderr, "Mode inconnu : %s (attendu : 2j ou ia)\n", value);
                return -1;
            }
            options->mode_set = true;
        } else if (strcmp(argv[i], "--difficulty") == 0 && i + 1 < argc) {
            if (!parse_difficulty(argv[++i], &options->difficulty)) {
                fprintf(stderr,
                        "Difficulte inconnue : %s "
                        "(attendu : facile, moyen ou difficile)\n",
                        argv[i]);
                return -1;
            }
            options->difficulty_set = true;
        } else {
            fprintf(stderr, "Option inconnue ou incomplete : %s\n", argv[i]);
            display_usage(argv[0]);
            return -1;
        }
    }
    return 0;
}

/* Demande le mode (et la difficulte si besoin) si non fournis en argument. */
static bool ask_missing_options(Options *options)
{
    if (!options->mode_set) {
        int choice = 0;
        printf("Mode de jeu :\n");
        printf("  1. Deux joueurs\n");
        printf("  2. Contre l'ordinateur\n");
        if (!input_read_int("Votre choix (1-2) : ", 1, 2, &choice)) {
            return false;
        }
        options->mode = (choice == 1) ? MODE_TWO_PLAYERS : MODE_VS_AI;
        options->mode_set = true;
    }

    if (options->mode == MODE_VS_AI && !options->difficulty_set) {
        int choice = 0;
        printf("Niveau de difficulte :\n");
        printf("  1. Facile   (coups aleatoires)\n");
        printf("  2. Moyen    (gagne ou bloque si possible)\n");
        printf("  3. Difficile (minimax, jeu parfait)\n");
        if (!input_read_int("Votre choix (1-3) : ", 1, 3, &choice)) {
            return false;
        }
        options->difficulty = (Difficulty)(choice - 1);
        options->difficulty_set = true;
    }
    return true;
}

int main(int argc, char **argv)
{
    Options options = {
        .use_color = isatty(STDOUT_FILENO) != 0,
        .mode_set = false,
        .mode = MODE_TWO_PLAYERS,
        .difficulty_set = false,
        .difficulty = DIFFICULTY_HARD,
    };

    int parsed = parse_args(argc, argv, &options);
    if (parsed > 0) {
        return EXIT_SUCCESS;
    }
    if (parsed < 0) {
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));
    display_welcome(options.use_color);

    /* Scores de la session : victoires X, victoires O, nuls. */
    int score_x = 0;
    int score_o = 0;
    int score_draw = 0;

    for (;;) {
        if (!ask_missing_options(&options)) {
            printf("\nAu revoir !\n");
            return EXIT_SUCCESS;
        }

        Game game;
        game_init(&game, options.mode, options.difficulty, options.use_color);

        bool completed = false;
        Cell winner = game_run(&game, &completed);
        if (!completed) {
            return EXIT_SUCCESS;
        }

        if (winner == CELL_X) {
            score_x++;
        } else if (winner == CELL_O) {
            score_o++;
        } else {
            score_draw++;
        }
        printf("Score : X = %d, O = %d, nuls = %d\n",
               score_x, score_o, score_draw);

        bool again = false;
        if (!input_read_yes_no("Rejouer ? (o/n) : ", &again) || !again) {
            printf("Au revoir !\n");
            return EXIT_SUCCESS;
        }
        printf("\n");
    }
}
