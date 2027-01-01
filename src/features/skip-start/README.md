# skip-start

**English** · [Português (Brasil)](docs/README.pt-BR.md) · [Português (Portugal)](docs/README.pt-PT.md) · [Español (España)](docs/README.es-ES.md) · [Español (México)](docs/README.es-MX.md) · [Français](docs/README.fr-FR.md) · [Deutsch](docs/README.de-DE.md) · [Italiano](docs/README.it-IT.md) · [Polski](docs/README.pl-PL.md) · [Русский](docs/README.ru-RU.md) · [한국어](docs/README.ko-KR.md) · [简体中文](docs/README.zh-CN.md) · [繁體中文](docs/README.zh-TW.md)

The game opens on a dark screen with two prompts at the bottom (the account picker and "Player") and does nothing until the player presses a button. This feature presses the button for the player.

This feature starts after the updater page closes. It uses `shared/gamestart.cpp` to check the title HUD, window focus and pause state. The game ignores the first few seconds of input, so it retries every half second while the title is up, up to 120 attempts. The pointer stays hidden on that screen.

When the launcher's input table is available and a pad is connected, `inputblock::press` adds A to the pad reading so the game starts in pad mode. Otherwise the feature uses `SendInput` to press Shift. On native launchers with TrueKeys loaded, it presses Enter instead. The standard TrueKeys menu bindings map Enter and a left click to Space, which accepts the profile. A custom binding for Enter can change that behaviour.

The keyboard path checks that the game window is still in front before sending a key. Enter waits for the user to release Enter, Alt, Ctrl, Shift and the Windows keys to avoid triggering a shortcut.

A launcher that makes its own Windows program from the game can pass this screen by itself, before any player has a pad, and the game may then say the controller is disconnected. The DLL turns that off as it is loaded (`src/main.cpp`), so only this feature passes the screen. Such a launcher's faster first load goes off with it.

The game's own button prompts follow the device found by `shared/devices.cpp`: `shared/input.cpp` writes it, as keyboard, Xbox or PlayStation, into the byte where the launcher keeps the last input kind (`shared/lastinput.cpp`, found at run time by its code pattern). If the byte is not found the log says so.
