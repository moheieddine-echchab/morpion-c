# Morpion

Jeu du **morpion** (tic-tac-toe) en **C11**, jouable dans le terminal.
Deux joueurs sur le même clavier, ou un joueur contre l'ordinateur
avec trois niveaux de difficulté — dont un niveau « difficile » basé
sur l'algorithme **minimax**, qui joue parfaitement et ne perd jamais.

## Fonctionnalités

- **Mode 2 joueurs** : X et O jouent à tour de rôle sur le même terminal.
- **Mode contre l'IA** (vous êtes X, l'ordinateur est O) :
  - *Facile* : coups aléatoires ;
  - *Moyen* : gagne dès que possible, bloque vos menaces, sinon aléatoire ;
  - *Difficile* : minimax avec préférence pour les victoires rapides —
    au mieux, vous pouvez obtenir un match nul.
- Affichage du plateau avec les numéros de cases (1 à 9) pour guider la saisie.
- Couleurs ANSI optionnelles (désactivées automatiquement si la sortie
  n'est pas un terminal, ou avec `--no-color`).
- Saisie robuste : les entrées invalides sont rejetées avec un message,
  sans planter le programme.
- Score de session (victoires X / O / matchs nuls) et possibilité de rejouer.
- Code modulaire, sans aucune dépendance externe, compilé avec
  `-Wall -Wextra -Werror`.
- Tests unitaires couvrant le plateau, la détection de victoire et l'IA,
  y compris une vérification exhaustive que l'IA difficile ne perd jamais.

## Compilation

Prérequis : un compilateur C11 (`gcc` ou `clang`) et `make`.

```sh
make        # compile le jeu -> ./morpion
make test   # compile et lance les tests unitaires
make run    # compile puis lance le jeu
make clean  # supprime les fichiers générés
```

Compilation manuelle équivalente :

```sh
gcc -std=c11 -Wall -Wextra -Werror -O2 -Iinclude -o morpion src/*.c
```

## Utilisation

```sh
./morpion                          # choix du mode au démarrage
./morpion --mode 2j                # deux joueurs
./morpion --mode ia                # contre l'ordinateur (difficulté demandée)
./morpion --mode ia --difficulty difficile
./morpion --no-color               # sans couleurs ANSI
./morpion --help                   # aide
```

Pendant la partie, entrez le numéro de la case où jouer :

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

X commence toujours. Le premier qui aligne trois symboles — en ligne,
en colonne ou en diagonale — gagne. Si le plateau se remplit sans
alignement, la partie est nulle.

## Tests

```sh
make test
```

Les tests (`tests/test_morpion.c`) vérifient :

- l'initialisation et la modification du plateau (coups valides/invalides) ;
- la détection des victoires (lignes, colonnes, diagonales) et du match nul ;
- le comportement de l'IA moyenne (coup gagnant, blocage) ;
- le comportement de l'IA difficile (coup gagnant, blocage) et, par
  exploration exhaustive de l'arbre de jeu, qu'elle ne perd jamais.

## Structure du projet

```
morpion-c/
├── include/
│   ├── board.h      Plateau : état, coups, détection de victoire
│   ├── ai.h         Intelligence artificielle et niveaux de difficulté
│   ├── display.h    Affichage terminal (couleurs ANSI optionnelles)
│   ├── input.h      Saisie utilisateur robuste
│   └── game.h       Boucle de jeu et modes de partie
├── src/
│   ├── board.c
│   ├── ai.c         Aléatoire, heuristique, minimax
│   ├── display.c
│   ├── input.c
│   ├── game.c
│   └── main.c       Point d'entrée, options en ligne de commande
├── tests/
│   └── test_morpion.c
├── docs/
│   ├── ARCHITECTURE.md
│   └── GAMEPLAY.md
├── Makefile
├── README.md
├── CHANGELOG.md
├── CONTRIBUTING.md
└── LICENSE
```

Chaque module a une responsabilité unique : la logique du plateau ne
connaît ni l'affichage ni la saisie, ce qui la rend testable
indépendamment (voir [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)).

## Licence

Distribué sous licence MIT — voir [LICENSE](LICENSE).
