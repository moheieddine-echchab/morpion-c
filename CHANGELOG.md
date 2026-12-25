# Changelog

Toutes les modifications notables de ce projet sont documentées ici.
Le format suit [Keep a Changelog](https://keepachangelog.com/fr/1.1.0/)
et le projet utilise le [versionnage sémantique](https://semver.org/lang/fr/).

## [1.0.0] - 2026-12-25

### Ajouté

- Jeu du morpion complet dans le terminal, en C11 sans dépendance.
- Mode deux joueurs sur le même terminal.
- Mode contre l'ordinateur avec trois niveaux de difficulté :
  facile (aléatoire), moyen (gagne/bloque), difficile (minimax parfait).
- Options en ligne de commande : `--mode`, `--difficulty`, `--no-color`, `--help`.
- Couleurs ANSI optionnelles, désactivées hors terminal.
- Score de session et rejouer sans relancer le programme.
- Tests unitaires (plateau, victoires, IA) lancés par `make test`,
  dont une vérification exhaustive que l'IA difficile ne perd jamais.
- Documentation : README, architecture et règles du jeu.
