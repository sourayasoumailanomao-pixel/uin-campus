# TP — Observer le cycle de vie : réponses

## Partie A
- **A.1** : les attributs sont construits avant le corps du constructeur de `Salle`, et
  détruits après le corps de son destructeur. La destruction est le film de la construction
  passé à l'envers.
- **A.2** : sans `const`, erreur de compilation : un temporaire ne peut pas être lié à une
  référence non constante. Avec `const`, la durée de vie du temporaire est prolongée jusqu'à
  la fin du bloc de la référence.
- **A.3** : la ligne « construction » apparaît, mais jamais la ligne « destruction » ;
  LeakSanitizer signale une fuite (l'objet et la chaîne qu'il contient).
- **A.4** : avec `std::make_unique`, la destruction a lieu automatiquement à la fin du bloc
  qui contient le pointeur (RAII).

## Partie B
- **B.1** : construction de `premier`, construction de `second`, destruction de `second`,
  destruction de `premier`, puis le message de l'exception. Le corps du destructeur de
  `Fragile` n'apparaît pas : l'objet n'a jamais été construit. Ses membres, eux, ont été
  détruits dans l'ordre inverse.
- **B.2** : construction des deux membres, puis, en fin de bloc, « corps du destructeur de
  Fragile », puis destruction de `second`, puis de `premier`.

## Partie C
| Variante | Copies |
|---|---|
| 1 : `push_back` sans `reserve` | 6 |
| 2 : `push_back` avec `reserve` | 3 |
| 3 : `emplace_back` sans `reserve` | 3 |
| 4 : `emplace_back` avec `reserve` | 0 |

- **C.2** : chaque `push_back(Traceur{"X"})` crée un temporaire, puis le copie dans le
  vecteur (3 copies). De plus, chaque dépassement de capacité provoque une réallocation qui
  copie les éléments existants vers le nouveau tableau : 1 copie lors du deuxième ajout,
  2 lors du troisième (3 copies). Total : 6.
- **C.3** : la variante 4. `emplace_back` construit l'objet directement dans le vecteur
  (pas de temporaire), et `reserve` évite toute réallocation.
- Au chapitre 9, avec un constructeur de déplacement `noexcept`, les copies des variantes 1
  à 3 deviendront des déplacements.
