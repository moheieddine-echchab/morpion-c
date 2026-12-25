#ifndef MORPION_AI_H
#define MORPION_AI_H

#include "board.h"

typedef enum {
    DIFFICULTY_EASY = 0,   /* Coups aleatoires. */
    DIFFICULTY_MEDIUM,     /* Gagne ou bloque si possible, sinon aleatoire. */
    DIFFICULTY_HARD        /* Minimax : jeu parfait, ne perd jamais. */
} Difficulty;

/**
 * Choisit un coup pour `ai_player` selon le niveau de difficulte.
 * Retourne un index de case libre (0..8), ou -1 si aucun coup n'est possible.
 * Le niveau facile/moyen utilise rand() : appeler srand() au demarrage.
 */
int ai_choose_move(const Board *board, Cell ai_player, Difficulty difficulty);

/** Nom lisible d'un niveau de difficulte ("facile", "moyen", "difficile"). */
const char *ai_difficulty_name(Difficulty difficulty);

#endif /* MORPION_AI_H */
