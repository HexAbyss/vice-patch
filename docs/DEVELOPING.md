# Developing

**English** · [Português (Brasil)](translations/pt-BR/DEVELOPING.md) · [Português (Portugal)](translations/pt-PT/DEVELOPING.md) · [Español (España)](translations/es-ES/DEVELOPING.md) · [Español (México)](translations/es-MX/DEVELOPING.md) · [Français](translations/fr-FR/DEVELOPING.md) · [Deutsch](translations/de-DE/DEVELOPING.md) · [Italiano](translations/it-IT/DEVELOPING.md) · [Polski](translations/pl-PL/DEVELOPING.md) · [Русский](translations/ru-RU/DEVELOPING.md) · [한국어](translations/ko-KR/DEVELOPING.md) · [简体中文](translations/zh-CN/DEVELOPING.md) · [繁體中文](translations/zh-TW/DEVELOPING.md)

## Layout

```
src
├── main.cpp          the DLL's entry and the loop; it knows no feature
├── features.cpp      the list of features, one line each
├── features.h
├── shared            code that more than one feature uses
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
│   └── update        the updater: checking, downloading, replacing files (no drawing)
└── features          one folder per fix, each with its own README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 the checks run by test.bat
scripts               sign-update.ps1, which signs a release
```

`main.cpp` starts a thread that calls every feature's `init` once and then its `tick` in a loop. A `Feature` is a name, an `init`, a `tick` and, optionally, a `start`, a `busy` and a `first` flag (see `src/shared/feature.h`). The game's startup has two blocks: the features marked `first` begin when the game has started (`gamestart.cpp`) and the rest only when none of them is `busy` any more. Today the first block is the updater and the pad cursor (the pointer has to stay hidden over the updater's page). The game's input is found and hidden from the game as soon as the game has started, so the first block's pages can keep the game from reacting to them.

To add a fix, make `src/features/<name>/`, write a `Feature` and add it to `src/features.cpp`. `build.bat` compiles every folder by itself, so file names can repeat between features. The one exception to "each folder alone" is `src/shared/update/`, which `build.bat` lists on its own line.

## Shared code

| File | What it gives |
|---|---|
| `game.cpp` | the game's state read from memory |
| `window.cpp` | finding the game window and whether it is in front |
| `devices.cpp` | the device of the latest real input, found by the mod alone: keyboard and mouse through low-level hooks, pads through XInput and Windows.Gaming.Input (PlayStation told from Xbox by vendor) |
| `input.cpp` | the last input device (keyboard or mouse against pad, and which pad) for the prompts and the pointer, from `devices.cpp` |
| `pad.cpp` | pad buttons from SDL3 and XInput, for the keys our own screens answer to |
| `inputblock.cpp` | hiding input from the game on every path (the launcher's table, SDL, XInput, keyboard messages and polling), and adding pad buttons to what it reads |
| `pausehook.cpp` | adding rows to the game's own pause list as it builds it, telling them from the rows of other mods, and noticing Accept on them (the method is in [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | asking a script extender for the two pause rows, when one with rows of its own is loaded |
| `texthook.cpp` | texts of our own for the game's labels |
| `pausemenu.cpp` | which pause row is selected, and (for the fallback) drawing a row as unselected with the game's own code |
| `gamelang.cpp` | the language set in the game, read from its pause-menu text |
| `lastinput.cpp` | the byte that says which kind of device was used last: only written, so the game's prompts follow the device found by `devices.cpp` |
| `gamestart.cpp` | when the game has started (the HUD component of its opening shows, read from the game's memory), which begins the startup blocks, and whether the opening is on |
| `settings.cpp` | what the player chose, in `hexabyss-update.ini` in the mods folder: the language, the star offer and each mod's own numbers |
| `inifile.cpp` | lays out a section of that file with a title and a description above each group of settings and an explanation after each value, so it can be edited by hand (`setValue` keeps that explanation when a value changes); `src/settings_layout.cpp` lists the groups of the Vice Patch section (a feature that keeps a new setting there adds its group) and `main.cpp` runs it once at the start |
| `ui.cpp` | the game's heading font, the bottom bar's prompts and the keys and buttons that answer them |
| `question.cpp` | the question panel in the game's style, with its answers, used by Exit game and the updater |
| `layered.h` | placing a transparent window over the game's 1080p layout, and drawing into it |
| `palms.cpp`, `palms_data.cpp` | the palm silhouettes of the full-screen pages, from two masks |
| `update/` | finding a newer release, verifying and replacing files, and how mods in one process share the check (see [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | hooks (also onto a function another mod has already hooked, with several mods installing at once) and the log |

## Build and try

`build.bat` makes `build\dist\VicePatch.dll`. Close the game, copy the DLL to its `mods` folder, start the game. The log is `VicePatch.log` next to the DLL, and the one from the run before is `VicePatch.previous.log`.

`test.bat` builds and runs the checks, which do not need the game.

## Things that bite

- `windows.h` defines `near` and `small`; do not use them as names.
- Define `NOMINMAX` and use `std::min` and `std::max` with GDI+.
- `__try` only works in small functions without C++ objects that need unwinding.
- The game's memory layout comes from one build. If a table is not found, the feature logs it and does nothing.
- Other mods hook the same functions, often at the same moment. Use `hook::installOrChain`, which reads the first bytes once and writes only if they are unchanged, and do not count on the order the hooks run in.
- Rows added to the pause list are found by their label, never by a place in the list: other mods add rows too, before and after.
