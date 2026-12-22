# Vice Patch

Fixes and small additions for GTA VI on [Vodka](https://github.com/skuza-oss/vodka), in one DLL. Think of it as an unofficial patch: each fix lives in its own folder and can be read on its own.

![Vice Patch: fixes for GTA VI on Vodka, in one file](art/vice-patch-banner.png)

## Install

1. Download [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extract it into Vodka's `mods` folder (Vodka launcher: **Mods > Open folder**). The zip holds `VicePatch.dll` and the licence at the top, so extract straight into `mods`.
3. Start the game.

No installer, no command prompt, no extra folder. To remove it, delete `VicePatch.dll`.

Later versions can update themselves: the DLL checks for a new release when the game starts and, once the game has loaded, shows a full-screen page that asks before installing anything. To turn that off, switch off "Check at startup" under Updates on the Mods page of the pause menu; no request is made after that. [docs/UPDATING.md](docs/UPDATING.md) has the details.

## What it does

- **Exit game:** an "Exit game" row at the end of the pause menu, in the game's language, with a confirmation question.
- **Mods page:** a "Mods" row above "Exit game" opens a page like the game's own Settings page, with a tab for each mod. Vice Patch's tab takes the game's screen filters off and has the switch for the update check.
- **Screen filters:** the dark vignette, the yellow-green tint, film grain, lens effects and heat haze, each turned down or off from the Mods page.
- **Skip start:** passes the dark title screen by itself.
- **Pad cursor:** when you play with a controller (a pad), the mouse pointer no longer shows up in the game. It comes back at the first keyboard or mouse input.
- **Updates:** a full-screen page tells you in the game when a new version is out and installs it if you say yes. It has its own language switch.

[docs/FEATURES.md](docs/FEATURES.md) describes each one, with screenshots.

Vice Patch runs on Vodka, whether the game is started from Vodka's own launcher or from the Americas Launcher (which starts the game through Vodka), and works with Xbox and PlayStation (DualSense) controllers as well as the keyboard and mouse. A PlayStation controller does not need Steam to move through the Mods and Exit rows: Vice Patch reads it from what the game itself reads.

## Gallery

### Exit game

| The row at the end of the pause menu | The confirmation question |
| --- | --- |
| ![The pause menu with an Exit game row](art/gallery/01-exit-row.jpg) | ![The question asked before the game closes](art/gallery/02-exit-question.jpg) |

### Skip start

![The title screen the game passes by itself](art/gallery/03-title-screen.jpg)

### Pad cursor

When you play with a controller, the mouse pointer stays on screen, over the map and the menus. This feature hides it at the first controller input and shows it again at the first keyboard or mouse input.

| On the map | On the splash screen |
| --- | --- |
| ![The map with the pointer hidden while a pad is in use](art/gallery/04-no-pointer-map.jpg) | ![The splash screen with the pointer hidden](art/gallery/05-no-pointer-splash.jpg) |

### Mods page and screen filters

| The Mods row above Exit game | The settings of Vice Patch's tab |
| --- | --- |
| ![The pause menu with a Mods row above Exit game](art/gallery/06-mods-row.jpg) | ![The Mods page with the screen filters](art/gallery/07-mods-screen-filters.jpg) |

The same spot with the game's screen filters on the left and taken off by Vice Patch on the right:

![The game with its screen filters next to the same scene with them removed](art/gallery/08-screen-filters.png)

## Logs

The DLL writes `VicePatch.log` next to itself, and keeps the one from the run before as `VicePatch.previous.log`. They say which version and language it found, what state the pause menu was in, and, in lines that start with `diagnostic:`, the Windows version, the files in the mods folder (names and sizes) and how many other modules are loaded in the game's process, with how many are of a kind known to hook games. No folder names, program names or other personal data are written, and nothing leaves your computer. Attach them to a bug report, and say which other mods you run. If the game crashes or something looks wrong, try once with only `VicePatch.dll` in the `mods` folder. If it works, put the other mods back one at a time to find the one that does not get along with it, and tell us which one. [SUPPORT.md](SUPPORT.md) has the steps.

## Notes

- Tested on Vodka only, on one game build: the executable is 120181760 bytes and its SHA-256 is `E95020B2FA4A721DB3DF59FDECF75621730AC559D8835252F6C3B658D5A08993`. On another build the DLL recognises nothing and does nothing, because the addresses it uses would be wrong, and the log never gets a `game image at` line (it shows `no game image found yet` once at the start, while the game loads, and `game image at` about a second later on a supported build). If the log stops there, open an issue with the size and hash of your executable (in PowerShell: `cd` to the game's folder, then `Get-FileHash` on the executable) and say where you got the game.
- The game's language is read from its own pause-menu text. Portuguese (Brazil) and English are checked against the game; the other translations of the row are this project's and may not match the game's wording. Without a match the system language is used.
- The memory addresses it reads come from [Vodka](https://github.com/skuza-oss/vodka) (GPL-3.0).

## Build

Visual Studio or the Build Tools with "Desktop development with C++", then `build.bat`. The DLL is `build\dist\VicePatch.dll`. The code is explained in [docs/DEVELOPING.md](docs/DEVELOPING.md).

Mod authors who want to add a row to the pause menu can follow [docs/PAUSE-MENU-ROWS.md](docs/PAUSE-MENU-ROWS.md), so that rows of different mods work together.

## Contributing

Found something wrong in the game on Vodka? Open an issue. Know how to fix it? Send a pull request. Both are welcome, and [CONTRIBUTING.md](CONTRIBUTING.md) explains how. Also see [SUPPORT.md](SUPPORT.md) and [SECURITY.md](SECURITY.md). Everyone taking part follows the [Code of Conduct](CODE_OF_CONDUCT.md).

## Licence

MIT, see [LICENSE](LICENSE).
