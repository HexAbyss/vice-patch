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
| [Vibration](#vibration) | the pad answers what you do on Vice Patch's screens |

The mod reads the language the game is set to, so the Exit game row and its exit screen follow it. Where that setting cannot be read, the language is told from the pause menu's words.

## Exit game

The pause menu has no way to leave the game. This adds a row at the end of the list, after Mods.

- Select it by going down from Mods or up from Map, with the D-pad, the stick or the arrow keys. A click works too.
- The game's own highlight leaves the row it was on, so only one row looks selected.
- Confirming opens the game's own full-screen alert with "Save and quit", "Cancel" and "Quit without saving". The last one has to be held, so a tap does nothing. Cancel goes back to the pause menu, and quitting closes the game window the way its close button does.
- "Save and quit" closes the game only after the new save is verified on disk; where no save folder is found, once the game has finished saving. If the save is not confirmed, the game stays open and the screen offers to try again, cancel or quit without saving.
- When the game's screen cannot be used, Vice Patch draws its own yes and no question instead. Its prompts show Xbox letters, PlayStation shapes or keys, depending on what you used last, and while it is up the game gets no input.

Details: [src/features/exit-game/README.md](../src/features/exit-game/README.md).

## Skip start

The game opens on a dark screen and waits for a button. The patch knows from the game's memory that this opening is on, and presses the button for you, with the pad first and a key as a fallback: Shift, or Enter on native launchers with TrueKeys. After the skip, the game shows the button prompts of the device you have (PlayStation or Xbox pad).

Details: [src/features/skip-start/README.md](../src/features/skip-start/README.md).

## Pad cursor

The mouse pointer stays on screen while you play with a pad. It is hidden at the first pad input and comes back at the first keyboard or mouse input. It also stays hidden on the title screen whichever device is used.

Details: [src/features/pad-cursor/README.md](../src/features/pad-cursor/README.md).

## Mods page

A "Mods" row sits above "Exit game" at the end of the pause menu. Confirming it (or clicking it) opens the game's own Settings screen with one tab, Vice Patch: the screen filters and, under them, "Check at startup" (Updates).

- The game draws and drives it like the rest of Settings, with the note on the selected row and the button prompts. The words are in the game's language.
- Restore Default puts the selected row back to its default and Restore All puts back every row: the filters at 10 (the game's own) and the update check on. The game's own settings are not touched.
- The choices are saved as you make them in `hexabyss-update.ini`, which explains each one in comments if you prefer to edit it by hand.
- When the game's screen cannot be used (for example, after a game update), Vice Patch draws a page of its own in the same style, with the same settings. There the shoulder buttons or Q and E change mod, the X button or key puts the row back to its default, and Back closes the page.

Details: [src/features/mods-menu/README.md](../src/features/mods-menu/README.md).

## Screen filters

The game puts a dark vignette on the edges and top of the screen, a warm yellow-green tint over the picture, and, in some effects, film grain, lens fringes and distortion, and heat haze over hot ground. Each one has a slider on the Vice Patch tab of the Mods page: 0 takes it off, 10 keeps the game's own (the default). The choice is remembered.

Details: [src/features/filters/README.md](../src/features/filters/README.md).

## Vibration

When you play with a pad, Vice Patch's own screens answer with a short pulse of its motors.

- Mods page, when the mod draws it itself: a pulse when it opens, on each move between rows, on each change of a value and on going back. L1 (LB) is felt on the left side of the pad and R1 (RB) on the right.
- Exit game: a pulse when the exit screen opens and on each choice, and another if the save is not confirmed.
- Update page: a double pulse when it appears, a pulse on each choice, and one at the end that tells whether the update worked.
- Keyboard and mouse never make the pad vibrate, and there is no setting to turn vibration off.
- It is made for Xbox pads, DualSense, DualSense Edge and DualShock 4, over USB or Bluetooth. So far it has been tried on a DualSense over USB.

Details: [DEVELOPING.md](DEVELOPING.md).
