# game-options

The timed autosave and its setting.

- A row "Autosave" under "Game Options" on the Vice Patch tab of the Mods page chooses the interval: 5, 10, 15, 20, 25 or 30 minutes, 15 by default. It is kept in the mod's settings file (`game_options.cpp`).
- When the interval is up the mod asks the game for a save, the same way "Save and exit" does (`exit-game/standalone_autosave.cpp`), and never closes the game.
- The timer counts time spent in the pause menu. A due save waits until the player is back in gameplay: not at the title screen, in the shop, in a menu, while "Save and exit" is running, or while the game itself is writing.
- While the save runs a small circle turns in the bottom-right corner for five seconds (`exit-game/gameplay_save_indicator.cpp`). It is drawn as a shape, not a picture, and its size, thickness and distance from the corner follow the game window's height (1080 high is the reference).
- The log says `game-options: interval autosave requested` when the timer fires, then the `standalone-save:` lines tell whether the save was written and verified.

Files: `game_options.cpp` (the choice and the timer).
