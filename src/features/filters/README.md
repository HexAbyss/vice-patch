# filters

Takes the game's screen filters off: the dark vignette, the yellow-green colour tint, film grain, lens effects (colour fringes and distortion) and heat haze. Each one keeps a share of the game's own filter, from 0 (off) to 100 (the game's, the default).

- The game's timecycle gives each frame one array of floats and applies its modifiers on top. A hook on that update runs the game's own code, then holds each value of a filter at its neutral value, or at the neutral value plus the kept share of what the game gave (`filters.cpp`). So a filter that is only turned down still follows the weather.
- The values are found by the joaat hash of their names in the game's own table of names (26 values in 5 filters). Each filter's values are listed in `kVars`.
- The addresses are those of the supported build (see the README at the top); the function's first bytes are checked before the hook goes in, and the hook is not installed while the table of names is empty. Without a match the filters do nothing.
- The choices are kept in the `[Vice Patch]` section of `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` and `heatHaze`, each a number from 0 to 100. Each one has a note after its value that says what it does, so the file can be edited by hand: change the number and restart the game, or use the sliders on the Mods page.
