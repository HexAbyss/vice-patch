# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · **Français** · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Le pointeur de la souris reste à l'écran pendant qu'une manette est utilisée. Cette fonction le masque à la première action à la manette et le réaffiche à la première action au clavier ou à la souris, comme le jeu bascule déjà ses invites entre manette et clavier.

- Le périphérique vient de `shared/devices.cpp`, qui observe lui-même les vraies entrées : le clavier et la souris par des hooks de bas niveau (les entrées injectées par un autre programme, comme la souris que le launcher crée à partir du stick sur la carte, ne comptent pas), et les manettes par XInput et Windows.Gaming.Input. Le pointeur est masqué tant que la dernière vraie entrée vient d'une manette et affiché tant qu'elle vient du clavier ou de la souris (`shared/input.cpp`).
- D'autres fonctions peuvent forcer le masquage du pointeur avec `input::hidePointer` (skip-start le fait sur l'écran titre).
- Le pointeur est mis à aucun par un hook sur le thread de la fenêtre du jeu, après chaque `WM_SETCURSOR` (`pad_cursor.cpp`).
