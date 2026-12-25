# Développement

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · **Français** · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## Organisation

```
src
├── main.cpp          le point d'entrée de la DLL et la boucle ; ne connaît aucune fonction
├── features.cpp      la liste des fonctions, une ligne chacune
├── features.h
├── shared            le code utilisé par plusieurs fonctions
│   ├── devices.cpp
│   ├── diagnostic.cpp
│   ├── extenderrows.cpp
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── gamestart.cpp
│   ├── hook.cpp
│   ├── inifile.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── layered.h
│   ├── log.cpp
│   ├── pad.cpp
│   ├── palms.cpp
│   ├── palms_data.cpp
│   ├── pausehook.cpp
│   ├── pausemenu.cpp
│   ├── question.cpp
│   ├── settings.cpp
│   ├── texthook.cpp
│   ├── ui.cpp
│   ├── window.cpp
│   └── update        la mise à jour : vérifier, télécharger, remplacer les fichiers (sans dessin)
└── features          un dossier par correctif, chacun avec son README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 les vérifications lancées par test.bat
scripts               sign-update.ps1, qui signe une release
```

`main.cpp` démarre un thread qui appelle une fois l'`init` de chaque fonction puis son `tick` en boucle. Une `Feature` est un nom, un `init`, un `tick` et, en option, un `start`, un `busy` et un indicateur `first` (voir `src/shared/feature.h`). Le démarrage du jeu compte deux blocs : les fonctions marquées `first` commencent quand le jeu a démarré (`gamestart.cpp`) et les autres seulement quand plus aucune d'elles n'est `busy`. Aujourd'hui, le premier bloc est la mise à jour et pad cursor (le pointeur doit rester masqué sur la page de mise à jour). Les commandes du jeu sont trouvées et lui sont masquées dès son démarrage, pour que les pages du premier bloc puissent l'empêcher d'y réagir.

Pour ajouter un correctif, créez `src/features/<name>/`, écrivez une `Feature` et ajoutez-la à `src/features.cpp`. `build.bat` compile chaque dossier séparément, les noms de fichiers peuvent donc se répéter d'une fonction à l'autre. La seule exception à « chaque dossier seul » est `src/shared/update/`, que `build.bat` liste sur sa propre ligne.

## Code partagé

| Fichier | Ce qu'il apporte |
|---|---|
| `game.cpp` | l'état du jeu lu en mémoire |
| `window.cpp` | trouver la fenêtre du jeu et savoir si elle est au premier plan |
| `devices.cpp` | le périphérique de la dernière vraie entrée, déterminé par le mod lui-même : clavier et souris par des hooks de bas niveau, manettes par XInput et Windows.Gaming.Input (PlayStation distinguée de Xbox par le fabricant) |
| `input.cpp` | le dernier périphérique d'entrée (clavier ou souris contre manette, et quelle manette) pour les invites et le pointeur, à partir de `devices.cpp` |
| `pad.cpp` | les boutons de la manette par SDL3 et XInput, pour les touches auxquelles répondent nos écrans |
| `inputblock.cpp` | masquer les commandes au jeu sur tous les chemins (la table du launcher, SDL, XInput, messages et interrogation du clavier) et ajouter des boutons de manette à ce qu'il lit |
| `pausehook.cpp` | ajouter des lignes à la liste de pause du jeu pendant qu'il la construit, les distinguer de celles d'autres mods et repérer la validation dessus (la méthode est dans [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | demander les deux lignes de pause à un extenseur de scripts quand un extenseur avec ses propres lignes est chargé |
| `texthook.cpp` | nos propres textes pour les libellés du jeu |
| `pausemenu.cpp` | quelle ligne de pause est sélectionnée et (pour la solution de repli) dessiner une ligne comme non sélectionnée avec le code du jeu |
| `gamelang.cpp` | la langue réglée dans le jeu, lue dans le texte du menu pause |
| `lastinput.cpp` | l'octet qui dit quel type de périphérique a servi en dernier : seulement écrit, pour que les invites du jeu suivent le périphérique trouvé par `devices.cpp` |
| `gamestart.cpp` | quand le jeu a démarré (le composant de HUD de l'ouverture s'affiche, lu dans la mémoire du jeu), ce qui lance les blocs de démarrage, et si l'ouverture est affichée |
| `settings.cpp` | ce que le joueur a choisi, dans `hexabyss-update.ini` du dossier mods : la langue, la proposition d'étoile et les nombres propres à chaque mod |
| `inifile.cpp` | met en page une section de ce fichier avec un titre et une description au-dessus de chaque groupe de réglages et une explication après chaque valeur, pour qu'il puisse être modifié à la main (`setValue` garde cette explication quand une valeur change) ; `src/settings_layout.cpp` liste les groupes de la section Vice Patch (une fonction qui y range un nouveau réglage ajoute son groupe) et `main.cpp` l'exécute une fois au début |
| `ui.cpp` | la police des titres du jeu, les invites de la barre du bas et les touches et boutons qui y répondent |
| `question.cpp` | le panneau de question dans le style du jeu, avec ses réponses, utilisé par Quitter le jeu et par la mise à jour |
| `layered.h` | placer une fenêtre transparente sur la disposition 1080p du jeu et y dessiner |
| `palms.cpp`, `palms_data.cpp` | les silhouettes de palmiers des pages en plein écran, à partir de deux masques |
| `update/` | trouver une version plus récente, vérifier et remplacer les fichiers, et la façon dont les mods d'un même processus partagent la vérification (voir [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | les hooks (y compris sur une fonction qu'un autre mod a déjà détournée, avec plusieurs mods qui installent en même temps) et le journal |

## Compiler et essayer

`build.bat` produit `build\dist\VicePatch.dll`. Fermez le jeu, copiez la DLL dans son dossier `mods`, lancez le jeu. Le journal est `VicePatch.log` à côté de la DLL, et celui du lancement précédent est `VicePatch.previous.log`.

`test.bat` compile et lance les vérifications, qui n'ont pas besoin du jeu.

## Pièges

- `windows.h` définit `near` et `small` ; ne les utilisez pas comme noms.
- Définissez `NOMINMAX` et utilisez `std::min` et `std::max` avec GDI+.
- `__try` ne fonctionne que dans de petites fonctions sans objets C++ à dérouler.
- La disposition mémoire du jeu vient d'une seule version. Si une table n'est pas trouvée, la fonction le journalise et ne fait rien.
- D'autres mods détournent les mêmes fonctions, souvent au même instant. Utilisez `hook::installOrChain`, qui lit les premiers octets une fois et n'écrit que s'ils sont inchangés, et ne comptez pas sur l'ordre d'exécution des hooks.
- Les lignes ajoutées à la liste de pause sont retrouvées par leur libellé, jamais par leur place dans la liste : d'autres mods ajoutent aussi des lignes, avant et après.
