#include "input.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_BUFFER_SIZE 128

/* Lit une ligne complete. Retourne false sur EOF sans aucune donnee. */
static bool read_line(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }
    /* Si la ligne depasse le tampon, consommer le reste. */
    if (strchr(buffer, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* Ignorer. */
        }
    }
    return true;
}

bool input_read_int(const char *prompt, int min, int max, int *out_value)
{
    char buffer[INPUT_BUFFER_SIZE];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        if (!read_line(buffer, sizeof(buffer))) {
            return false;
        }

        char *end = NULL;
        long value = strtol(buffer, &end, 10);

        /* Rejeter : aucun chiffre, caracteres en trop, hors limites. */
        bool trailing_ok = true;
        if (end != NULL) {
            while (*end != '\0') {
                if (!isspace((unsigned char)*end)) {
                    trailing_ok = false;
                    break;
                }
                end++;
            }
        }

        if (end == buffer || !trailing_ok || value < min || value > max) {
            printf("Saisie invalide : entrez un nombre entre %d et %d.\n",
                   min, max);
            continue;
        }

        *out_value = (int)value;
        return true;
    }
}

bool input_read_move(const char *prompt, int *out_index)
{
    int number = 0;
    if (!input_read_int(prompt, 1, 9, &number)) {
        return false;
    }
    *out_index = number - 1;
    return true;
}

bool input_read_yes_no(const char *prompt, bool *out_yes)
{
    char buffer[INPUT_BUFFER_SIZE];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        if (!read_line(buffer, sizeof(buffer))) {
            return false;
        }

        /* Premiere lettre non-espace, en minuscule. */
        const char *p = buffer;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        char answer = (char)tolower((unsigned char)*p);

        if (answer == 'o' || answer == 'y') {
            *out_yes = true;
            return true;
        }
        if (answer == 'n') {
            *out_yes = false;
            return true;
        }
        printf("Repondez par 'o' (oui) ou 'n' (non).\n");
    }
}
