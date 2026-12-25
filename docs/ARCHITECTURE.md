# Architecture

Le projet est découpé en modules à responsabilité unique. Les
dépendances vont dans un seul sens : la logique pure (`board`, `ai`)
ne connaît ni le terminal ni la saisie, ce qui permet de la tester
sans interaction.

```
        main.c
          │
        game.c ──────┬──────────┬───────────┐
          │          │          │           │
       board.c     ai.c     display.c    input.c
          ▲          │
          └──────────┘
        (ai lit le plateau)
```

## Modules

### `board` — l'état du jeu

- Représente le plateau comme un tableau de 9 cellules (`Cell` :
  `CELL_EMPTY`, `CELL_X`, `CELL_O`), indexées de 0 à 8.
- `board_place()` valide chaque coup (index, joueur, case libre) et
  ne modifie rien en cas d'échec.
- `board_winner()` teste les 8 alignements gagnants (3 lignes,
  3 colonnes, 2 diagonales).
- Aucune entrée/sortie : entièrement testable.

### `ai` — l'adversaire informatique

Trois niveaux, du plus simple au plus fort :

| Niveau    | Stratégie                                                        |
|-----------|------------------------------------------------------------------|
| Facile    | Coup aléatoire parmi les cases libres.                           |
| Moyen     | Coup gagnant si possible, sinon blocage de la menace adverse, sinon aléatoire. |
| Difficile | Minimax exhaustif : explore tout l'arbre de jeu. Le score est ajusté par la profondeur pour préférer les victoires rapides et retarder les défaites. Jeu parfait : ne perd jamais. |

L'IA travaille sur une copie du plateau et ne modifie jamais l'original.

### `display` — l'affichage

Affiche le plateau (numéros de cases pour les cases vides), le résultat
et l'aide. Les couleurs ANSI sont optionnelles et contrôlées par un
booléen ; `main` les désactive automatiquement quand la sortie n'est
pas un terminal (`isatty`).

### `input` — la saisie

Lit des lignes complètes avec `fgets` puis les analyse avec `strtol`,
plutôt que `scanf` : les saisies invalides (texte, nombre hors limites,
caractères en trop) sont rejetées proprement et redemandées, et la fin
d'entrée (EOF, Ctrl+D) est signalée à l'appelant au lieu de boucler.

### `game` — la boucle de partie

Alterne les tours selon le mode (deux joueurs ou contre l'IA), applique
les coups via `board_place()`, affiche le plateau après chaque coup et
s'arrête dès que `board_is_finished()` est vrai.

### `main` — le point d'entrée

Analyse les options (`--mode`, `--difficulty`, `--no-color`, `--help`),
demande ce qui manque, tient le score de session et propose de rejouer.

## Tests

`tests/test_morpion.c` teste `board` et `ai` directement, sans terminal.
Le test le plus fort explore **toutes** les parties possibles de X contre
l'IA difficile et vérifie que X ne gagne jamais — une preuve par
énumération que le minimax est correct.
