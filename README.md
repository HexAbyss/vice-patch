# Vice Patch

Fixes and small additions, in one DLL. Think of it as an unofficial patch: each fix lives in its own folder and can be read on its own.

![Vice Patch](art/vice-patch-banner.png)

**English** · [Português (Brasil)](docs/translations/pt-BR/README.md) · [Português (Portugal)](docs/translations/pt-PT/README.md) · [Español (España)](docs/translations/es-ES/README.md) · [Español (México)](docs/translations/es-MX/README.md) · [Français](docs/translations/fr-FR/README.md) · [Deutsch](docs/translations/de-DE/README.md) · [Italiano](docs/translations/it-IT/README.md) · [Polski](docs/translations/pl-PL/README.md) · [Русский](docs/translations/ru-RU/README.md) · [한국어](docs/translations/ko-KR/README.md) · [简体中文](docs/translations/zh-CN/README.md) · [繁體中文](docs/translations/zh-TW/README.md)

## Install

1. Download [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extract it into the `mods` folder (in the launcher: **Mods > Open folder**). The zip holds `VicePatch.dll` and the licence at the top, so extract straight into `mods`.
3. Start the game.

No installer, no command prompt, no extra folder. To remove it, delete `VicePatch.dll`.

Later versions can update themselves: the DLL checks for a new release when the game starts and, once the game has loaded, shows a full-screen page that asks before installing anything. To turn that off, switch off "Check at startup" under Updates on the Mods page of the pause menu; no request is made after that. [docs/UPDATING.md](docs/UPDATING.md) has the details.

## What it does

- **Exit game:** an "Exit game" row at the end of the pause menu, in the game's language, which opens the game's own screen to save and quit, cancel, or quit without saving (held). When the launcher gives its data folder, "Save and quit" checks for a new autosave there before closing.
- **Mods page:** a "Mods" row above "Exit game" opens the game's own Settings screen with a tab for Vice Patch, which takes the game's screen filters off and has the switch for the update check.
- **Screen filters:** the dark vignette, the yellow-green tint, film grain, lens effects and heat haze, each turned down or off from the Mods page.
- **Skip start:** passes the dark title screen by itself. On native launchers with TrueKeys loaded, the keyboard fallback presses Enter to accept the profile. A usable controller still takes priority.
- **Pad cursor:** when you play with a controller (a pad), the mouse pointer no longer shows up in the game. It comes back at the first keyboard or mouse input.
- **Vibration:** with a controller, the mod's own screens answer each move and choice with a short pulse.
- **Updates:** a full-screen page tells you in the game when a new version is out and installs it if you say yes. It has its own language switch.

[docs/FEATURES.md](docs/FEATURES.md) describes each one.

Vice Patch checks for the pause menu's Settings row before adding Mods and Exit game. This keeps shop descriptions and item counters from appearing more than once when Vice Patch adds the rows itself.

Vice Patch works with Xbox and PlayStation (DualSense) controllers as well as the keyboard and mouse. A PlayStation controller does not need Steam to move through the Mods and Exit rows: Vice Patch reads it from what the game itself reads. The same goes for a launcher that makes its own Windows program from the game. Such a launcher can also pass the title screen by itself or add its own Exit row. Vice Patch turns both off as it is loaded, so each happens once. The launcher's faster first load goes off with the first one.

## Logs

The DLL writes `VicePatch.log` next to itself, and keeps the one from the run before as `VicePatch.previous.log`. They say which version and language it found, what state the pause menu was in, and, in lines that start with `diagnostic:`, the Windows version, the files in the mods folder (names and sizes) and how many other modules are loaded in the game's process, with how many are of a kind known to hook games. No folder names, program names or other personal data are written, and nothing leaves your computer. Attach them to a bug report, and say which other mods you run. If the game crashes or something looks wrong, try once with only `VicePatch.dll` in the `mods` folder. If it works, put the other mods back one at a time to find the one that does not get along with it, and tell us which one. [SUPPORT.md](SUPPORT.md) has the steps.

## Build

Visual Studio or the Build Tools with "Desktop development with C++", then `build.bat`. The DLL is `build\dist\VicePatch.dll`. The code is explained in [docs/DEVELOPING.md](docs/DEVELOPING.md).

Mod authors who want to add a row to the pause menu can follow [docs/PAUSE-MENU-ROWS.md](docs/PAUSE-MENU-ROWS.md), so that rows of different mods work together.

## Contributing

Found something wrong in the game? Open an issue. Know how to fix it? Send a pull request. Both are welcome, and [CONTRIBUTING.md](CONTRIBUTING.md) explains how. Also see [SUPPORT.md](SUPPORT.md) and [SECURITY.md](SECURITY.md). Everyone taking part follows the [Code of Conduct](CODE_OF_CONDUCT.md).

## Licence

MIT, see [LICENSE](LICENSE).
