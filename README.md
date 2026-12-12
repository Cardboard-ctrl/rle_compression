# Atelier RLE C++

Base d'exercices pour apprendre la compression Run-Length Encoding (RLE) en C++.

## Développement dans le Dev Container

1. Ouvrir le dossier dans VS Code.
2. Exécuter `Dev Containers: Open Folder in Container`.
3. Compiler et lancer les tests :

```bash
cmake -B build -S .
cmake --build build
./build/rle_tool
```

## Exercices

Les emplacements à compléter sont indiqués par `TODO` dans `src/rle.cpp` et `src/main.cpp`.

- Exercice 1 : implémenter `rle_encoder()` et `rle_decoder()`.
- Exercice 2 : implémenter la lecture et l'écriture binaires, puis les modes `c` et `d`.

À la fin de l'implémentation :

```bash
./build/rle_tool
./build/rle_tool c fichier.txt fichier.rle
./build/rle_tool d fichier.rle fichier_reconstruit.txt
cmp fichier.txt fichier_reconstruit.txt
```

Voir le sujet de l'atelier pour les consignes détaillées et les cas limites.
