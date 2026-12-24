# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · **Deutsch** · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Der Mauszeiger bleibt auf dem Bildschirm, während ein Controller benutzt wird. Diese Funktion blendet ihn bei der ersten Controller-Eingabe aus und bei der ersten Tastatur- oder Mauseingabe wieder ein, so wie das Spiel seine Tastenhinweise bereits zwischen Controller und Tastatur umschaltet.

- Das Gerät kommt aus `shared/devices.cpp`, das die echten Eingaben selbst beobachtet: Tastatur und Maus über Low-Level-Hooks (Eingaben, die ein anderes Programm einspeist, etwa die Maus, die der Launcher auf der Karte aus dem Stick erzeugt, zählen nicht) und die Controller über XInput und Windows.Gaming.Input. Der Zeiger ist verborgen, solange die letzte echte Eingabe von einem Controller kommt, und sichtbar, solange sie von Tastatur oder Maus kommt (`shared/input.cpp`).
- Andere Funktionen können den Zeiger mit `input::hidePointer` zwangsweise verbergen (skip-start tut das auf dem Titelbildschirm).
- Der Zeiger wird durch einen Hook im Thread des Spielfensters nach jedem `WM_SETCURSOR` auf keinen gesetzt (`pad_cursor.cpp`).
