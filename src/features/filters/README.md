# filters

**English** · [Português (Brasil)](docs/README.pt-BR.md) · [Português (Portugal)](docs/README.pt-PT.md) · [Español (España)](docs/README.es-ES.md) · [Español (México)](docs/README.es-MX.md) · [Français](docs/README.fr-FR.md) · [Deutsch](docs/README.de-DE.md) · [Italiano](docs/README.it-IT.md) · [Polski](docs/README.pl-PL.md) · [Русский](docs/README.ru-RU.md) · [한국어](docs/README.ko-KR.md) · [简体中文](docs/README.zh-CN.md) · [繁體中文](docs/README.zh-TW.md)

Takes the game's screen filters off: the dark vignette, the yellow-green colour tint, film grain, lens effects (colour fringes and distortion) and heat haze. Each one keeps a share of the game's own filter, from 0 (off) to 100 (the game's, the default).

- The game's timecycle gives each frame one array of floats and applies its modifiers on top. A hook on that update runs the game's own code, then holds each value of a filter at its neutral value, or at the neutral value plus the kept share of what the game gave (`filters.cpp`). So a filter that is only turned down still follows the weather.
- The values are found by the joaat hash of their names in the game's own table of names (26 values in 5 filters). Each filter's values are listed in `kVars`.
- The addresses are those of the supported build; the function's first bytes are checked before the hook goes in, and the hook is not installed while the table of names is empty. Without a match the filters do nothing. A function another mod has already hooked counts as well: the filters' hook goes in front of that one, and both run.
- The choices are kept in the `[Vice Patch]` section of `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` and `heatHaze`, each a number from 0 to 100. Each one has a note after its value that says what it does, so the file can be edited by hand: change the number and restart the game, or use the sliders on the Mods page.
