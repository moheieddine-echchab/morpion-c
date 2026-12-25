#ifndef MORPION_DISPLAY_H
#define MORPION_DISPLAY_H

#include <stdbool.h>

#include "board.h"

/** Affiche le titre et un court mode d'emploi. */
void display_welcome(bool use_color);

/**
 * Affiche le plateau. Les cases vides montrent leur numero (1 a 9)
 * pour guider la saisie. Couleurs ANSI optionnelles.
 */
void display_board(const Board *board, bool use_color);

/** Affiche le resultat final : victoire de X/O ou match nul. */
void display_result(const Board *board, bool use_color);

/** Affiche l'aide en ligne de commande. */
void display_usage(const char *program_name);

#endif /* MORPION_DISPLAY_H */
