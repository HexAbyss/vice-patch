# exit-game

**English** · [Português (Brasil)](docs/README.pt-BR.md) · [Português (Portugal)](docs/README.pt-PT.md) · [Español (España)](docs/README.es-ES.md) · [Español (México)](docs/README.es-MX.md) · [Français](docs/README.fr-FR.md) · [Deutsch](docs/README.de-DE.md) · [Italiano](docs/README.it-IT.md) · [Polski](docs/README.pl-PL.md) · [Русский](docs/README.ru-RU.md) · [한국어](docs/README.ko-KR.md) · [简体中文](docs/README.zh-CN.md) · [繁體中文](docs/README.zh-TW.md)

Adds two rows to the pause menu, "Mods" and "Exit game" (in that order), and, before closing, a question in the style of the game's own save and load questions (a dark panel at the bottom of the screen with a heading, a pink rule, a line of text and the yes and no prompts). Everything is in the game's language.

- The two rows are rows of the game's own pause list: the game builds them with its own code, so they move, highlight and slide in like the others, with the pad, the keyboard and the mouse. They go at the end of the list, after the rows other mods put next to Settings. Confirm, or click, on Exit game to open the question; on Mods it opens the Mods page (`features/mods-menu`), which has the screen and the input until it is closed.
- Each row is a copy of the Settings row, made while the game reads the list's description (`shared/pausehook.cpp`). The copy gets a name no other row of the list has, because the game finds a row's focus by its name, and a label of its own, which is a hash the game looks up in its text tables; a hook on that lookup answers these hashes with the text in the game's language (`shared/texthook.cpp`), and the Quit and Game icons are the game's own. The rows are told apart from the others by that label, not by their place in the list, so they stay right when other mods add rows of their own anywhere. A hook on the game's command router notices the Accept pressed on one of these rows and keeps it from the game. [PAUSE-MENU-ROWS.md](../../../docs/PAUSE-MENU-ROWS.md) explains the method for other mods.
- If the game build is not the one the addresses were taken from, or a hook fails, nothing is changed in the game and the two rows are drawn over it by a transparent window (`overlay.cpp`), as before: the game's own row is then drawn as unselected while ours is selected (`shared/pausemenu.cpp`). The log says which of the two is in use (`exit-game: the pause rows are ...`).
- Yes: pad cross / Xbox A, Enter, or a click on the prompt. It posts `WM_CLOSE` to the game window, and if the process is still alive 10 seconds later it ends it.
- No: pad circle / Xbox B, Esc or Backspace, or a click on the prompt.
- The prompts show the keys, the PlayStation shapes or the Xbox letters, whichever device was used last (`shared/devices.cpp`). With a pad in use the pointer is not shown over the question.
- The language comes from `shared/gamelang.cpp`, which reads the game's pause-menu text once per opening of the menu. If it finds nothing it uses the system language.
- Which row is selected is read from the game's memory (`pausemenu::selectedRow()`), so it is right whatever moved the selection, and the row's label says whether it is one of these two.
- The hooks follow the ones other mods already put on the same functions, and do not break when several mods install theirs at the same moment (`shared/hook.cpp`).

While the question is up the game gets no pad or keyboard input (`shared/inputblock.cpp`), so answering it does not also press back or confirm in the pause menu. A button held through the answer stays hidden until it is let go.

If the patch's loop stalls for a quarter of a second, the hidden input is given back to the game by itself (`inputblock::heartbeat()`), and a tick that takes over 100 ms is logged.

Limits: if the input table is not found in this launcher, the log says so, and the game sees the answer too. Hiding works on every path a button reaches the game by: the launcher's pad table, SDL, XInput (a Steam virtual pad included), the keyboard table, window and raw-input messages and key polling, as `shared/inputblock.cpp` describes.

Files: `exit_game.cpp` (the behaviour), `overlay.cpp` (the drawing, for the fallback), `strings.cpp` (the text; the translations are this project's, not the game's, apart from the Portuguese and English item names checked against the game).


## Save and exit (autosave)

The second row is "Save and exit". Choosing it closes the pause menu, asks the game for a save (`standalone_autosave.cpp`), checks that a new version of the SARC0015 save was written and can be read, and only then closes the game window normally. If the save cannot be confirmed the game stays open and a choice is shown: quit without saving, or return to the game.

- Strips in the style of the game's own panels show the progress: "Autosaving" (at least three seconds), then "Exiting game". After eight seconds a "Quit now without saving" button is offered, never while the game is handing over or writing the save.
- The row reads "Saving..." with a turning circle while it works. Opening the pause menu again mid-flow pauses the flow, and the game's own write is never interrupted.
- The loading circle windows are shown once at game start with no opacity (`question::warm`), so no window appears for the first time at the click; that first appearance used to flash the window behind the game for a moment.
- Escape for the player is sent as a real key press and through the key table (`inputblock::pressKey`).
- Two ways to ask, one flow. Without VISE the mod hooks the game's script thread and calls the game's own autosave request; the game commits the save on its own schedule, about 40 seconds later. With VISE present the same DLL also runs as its plugin (`src/vise_plugin.cpp`, `VicePatchViseTick`) and asks with `MISC::_REQUEST_SCRIPT_SAVE` on VISE's script thread, which is written in about two seconds. `auto_vise_install.cpp` puts the plugin copy in `plugins\` when VISE is installed. Both ways wait for the same check on disk before the game closes.
