# Contribuer

Merci de votre intérêt pour ce projet ! Les contributions sont bienvenues :
corrections de bugs, améliorations de l'IA, de l'affichage ou de la
documentation.

## Démarrer

```sh
make        # compiler le jeu
make test   # lancer les tests unitaires
```

## Règles du projet

- **C11** uniquement, sans dépendance externe.
- Le code doit compiler sans avertissement avec
  `gcc -std=c11 -Wall -Wextra -Werror`.
- Garder la séparation des modules : la logique du plateau (`board`)
  ne doit dépendre ni de l'affichage ni de la saisie.
- Toute nouvelle logique doit être couverte par un test dans
  `tests/test_morpion.c`, et `make test` doit passer.
- Commentaires et messages utilisateur en français, code et noms
  d'identifiants en anglais.
- Mettre à jour `CHANGELOG.md` pour tout changement visible.

## Proposer un changement

1. Créez une branche depuis `main`.
2. Faites vos modifications en gardant des commits petits et ciblés.
3. Vérifiez `make clean && make && make test`.
4. Ouvrez une pull request en décrivant le changement et sa motivation.
