#ifndef MORPION_INPUT_H
#define MORPION_INPUT_H

#include <stdbool.h>

/**
 * Lit un entier entre `min` et `max` (inclus) sur l'entree standard,
 * en redemandant tant que la saisie est invalide.
 * Retourne false si l'entree est fermee (EOF).
 */
bool input_read_int(const char *prompt, int min, int max, int *out_value);

/**
 * Demande un coup : un numero de case entre 1 et 9.
 * Ecrit l'index correspondant (0..8) dans `out_index`.
 * Retourne false si l'entree est fermee (EOF).
 */
bool input_read_move(const char *prompt, int *out_index);

/** Demande une reponse oui/non. Retourne false sur EOF. */
bool input_read_yes_no(const char *prompt, bool *out_yes);

#endif /* MORPION_INPUT_H */
