# Features

**English** · [Português (Brasil)](translations/pt-BR/FEATURES.md) · [Português (Portugal)](translations/pt-PT/FEATURES.md) · [Español (España)](translations/es-ES/FEATURES.md) · [Español (México)](translations/es-MX/FEATURES.md) · [Français](translations/fr-FR/FEATURES.md) · [Deutsch](translations/de-DE/FEATURES.md) · [Italiano](translations/it-IT/FEATURES.md) · [Polski](translations/pl-PL/FEATURES.md) · [Русский](translations/ru-RU/FEATURES.md) · [한국어](translations/ko-KR/FEATURES.md) · [简体中文](translations/zh-CN/FEATURES.md) · [繁體中文](translations/zh-TW/FEATURES.md)

Everything Vice Patch does, one section per feature. Each feature also has a README in its folder under `src/features/` with the details of how it works.

| Feature | What it does |
|---|---|
| [Exit game](#exit-game) | an "Exit game" row at the end of the pause menu |
| [Mods page](#mods-page) | a "Mods" row above Exit and a page with each mod's settings |
| [Screen filters](#screen-filters) | takes the game's vignette, colour tint, grain, lens effects and heat haze off |
| [Skip start](#skip-start) | passes the dark title screen by itself |
| [Pad cursor](#pad-cursor) | hides the mouse pointer while a pad is in use |

The game's language is read from its own pause-menu text, so the Exit game row and its question follow the language set in the game.

## Exit game

The pause menu has no way to leave the game. This adds a row at the end of the list, after Mods.

- Select it by going down from Mods or up from Map, with the D-pad, the stick or the arrow keys. A click works too.
- The game's own highlight leaves the row it was on, so only one row looks selected.
- Confirming opens a question in the style of the game's save and load questions. Yes closes the game window the way its close button does; No goes back to the menu.
- The prompts show Xbox letters, PlayStation shapes or keys, depending on what you used last.
- While the question is up the game gets no input, so answering does not also press a button in the menu.

Details: [src/features/exit-game/README.md](../src/features/exit-game/README.md).

## Skip start

The game opens on a dark screen and waits for a button. The patch knows from the game's memory that this opening is on, and presses the button for you, with the pad first and Shift as a fallback. After the skip, the game shows the button prompts of the device you have (PlayStation or Xbox pad).

Details: [src/features/skip-start/README.md](../src/features/skip-start/README.md).

## Pad cursor

The mouse pointer stays on screen while you play with a pad. It is hidden at the first pad input and comes back at the first keyboard or mouse input. It also stays hidden on the title screen whichever device is used.

Details: [src/features/pad-cursor/README.md](../src/features/pad-cursor/README.md).

## Mods page

A "Mods" row sits above "Exit game" at the end of the pause menu. Confirming it (or clicking it) opens a page made like the game's Settings page: the mods are the tabs on top, the selected mod's settings are the rows on the left, and a note on the selected row is on the right.

- Up and down move between rows, left and right change a value (held, they repeat), the shoulder buttons or Q and E change mod, the X button or key puts the row back to its default, and Back closes the page.
- Everything is also clickable. The page has sliders, switches, choices and radios, in the game's style.
- Vice Patch's tab has the screen filters and, under them, "Check at startup" (Updates). The choices are kept in `hexabyss-update.ini`, which explains each one in comments if you prefer to edit it by hand.
- The page is in the game's language and covers the pause menu while it is open; the game gets no input meanwhile.

Details: [src/features/mods-menu/README.md](../src/features/mods-menu/README.md).

## Screen filters

The game puts a dark vignette on the edges and top of the screen, a warm yellow-green tint over the picture, and, in some effects, film grain, lens fringes and distortion, and heat haze over hot ground. Each one has a slider on the Vice Patch tab of the Mods page: 0 takes it off, 10 keeps the game's own (the default). The choice is remembered.

Details: [src/features/filters/README.md](../src/features/filters/README.md).
