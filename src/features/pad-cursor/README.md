# pad-cursor

**English** · [Português (Brasil)](docs/README.pt-BR.md) · [Português (Portugal)](docs/README.pt-PT.md) · [Español (España)](docs/README.es-ES.md) · [Español (México)](docs/README.es-MX.md) · [Français](docs/README.fr-FR.md) · [Deutsch](docs/README.de-DE.md) · [Italiano](docs/README.it-IT.md) · [Polski](docs/README.pl-PL.md) · [Русский](docs/README.ru-RU.md) · [한국어](docs/README.ko-KR.md) · [简体中文](docs/README.zh-CN.md) · [繁體中文](docs/README.zh-TW.md)

The mouse pointer stays on screen while a pad is in use. This hides it at the first pad input and shows it again at the first keyboard or mouse input, the way the game already switches its button prompts between pad and keyboard.

- The device comes from `shared/devices.cpp`, which watches the real input itself: the keyboard and mouse through low-level hooks (input that another program injects, such as the mouse the launcher makes from the stick on the map, does not count), and the pads through XInput and Windows.Gaming.Input. The pointer is hidden while the latest real input is a pad's and shown while it is the keyboard's or the mouse's (`shared/input.cpp`).
- Other features can force the pointer hidden with `input::hidePointer` (skip-start does, on the title screen).
- The pointer is set to none by a hook on the game window's thread, after each `WM_SETCURSOR` (`pad_cursor.cpp`).
