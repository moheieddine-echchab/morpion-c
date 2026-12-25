# Règles du jeu

Le morpion se joue sur une grille de 3 × 3 cases, numérotées ainsi :

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

## Déroulement

1. **X commence toujours.**
2. À tour de rôle, chaque joueur choisit une case libre en entrant son
   numéro (1 à 9). Une case déjà occupée est refusée.
3. Le premier joueur qui aligne **trois de ses symboles** — en ligne,
   en colonne ou en diagonale — gagne la partie.
4. Si les 9 cases sont remplies sans alignement, la partie est **nulle**.

## Modes

- **Deux joueurs** : X et O sont joués par deux humains sur le même
  terminal.
- **Contre l'ordinateur** : vous jouez X, l'ordinateur joue O, avec
  trois niveaux de difficulté :
  - *Facile* : l'ordinateur joue au hasard — idéal pour débuter.
  - *Moyen* : l'ordinateur prend ses coups gagnants et bloque les
    vôtres, mais ne planifie pas à l'avance.
  - *Difficile* : l'ordinateur joue parfaitement (algorithme minimax).
    Il est impossible de le battre ; le meilleur résultat possible est
    le match nul.

## Astuces

- Le centre (case 5) est la case la plus forte : elle appartient à
  4 alignements possibles.
- Les coins (1, 3, 7, 9) valent mieux que les bords (2, 4, 6, 8).
- Contre un adversaire parfait, ouvrir dans un coin et répondre
  correctement mène au match nul — toute erreur est punie.
