# Developing

## Layout

```
src
├── main.cpp          the DLL's entry and the loop; it knows no feature
├── features.cpp      the list of features, one line each
├── features.h
├── shared            code that more than one feature uses
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── hook.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── log.cpp
│   ├── pad.cpp
│   ├── pausemenu.cpp
│   └── window.cpp
└── features          one folder per fix, each with its own README.md
    ├── exit-game
    ├── pad-cursor
    └── skip-start
```

`main.cpp` starts a thread that calls every feature's `init` once and then its `tick` in a loop. A `Feature` is a name, an `init` and a `tick` (see `src/shared/feature.h`).

To add a fix, make `src/features/<name>/`, write a `Feature` and add it to `src/features.cpp`. `build.bat` compiles every folder by itself, so file names can repeat between features.

## Shared code

| File | What it gives |
|---|---|
| `game.cpp` | the game's state read from memory, with addresses taken from Vodka |
| `window.cpp` | finding the game window and whether it is in front |
| `input.cpp` | the last input device (keyboard or mouse against pad) and the pointer |
| `pad.cpp` | pad buttons from SDL3 and XInput, and whether the pad is a PlayStation one |
| `inputblock.cpp` | hiding input from the game, and adding pad buttons to what it reads |
| `pausemenu.cpp` | finding the pause menu's list and drawing a row as unselected with the game's own code |
| `gamelang.cpp` | the language set in the game, read from its pause-menu text |
| `lastinput.cpp` | Vodka's byte that says which kind of device was used last, for the button prompts |
| `hook.cpp`, `log.cpp` | hooks and the log |

## Build and try

`build.bat` makes `build\dist\VicePatch.dll`. Close Vodka, copy the DLL to its `mods` folder, start the game. The log is `VicePatch.log` next to the DLL, and the one from the run before is `VicePatch.previous.log`.

## Things that bite

- `windows.h` defines `near` and `small`; do not use them as names.
- Define `NOMINMAX` and use `std::min` and `std::max` with GDI+.
- `__try` only works in small functions without C++ objects that need unwinding.
- The game's memory layout comes from one build. If a table is not found, the feature logs it and does nothing.
