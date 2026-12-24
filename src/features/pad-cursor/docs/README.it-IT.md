# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · **Italiano** · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Il puntatore del mouse resta a schermo mentre si usa un controller. Questa funzione lo nasconde al primo input del controller e lo mostra di nuovo al primo input di tastiera o mouse, come il gioco già cambia i suoi comandi tra controller e tastiera.

- Il dispositivo arriva da `shared/devices.cpp`, che osserva direttamente l'input vero: tastiera e mouse tramite hook di basso livello (l'input iniettato da un altro programma, come il mouse che il launcher ricava dalla levetta sulla mappa, non conta) e i controller tramite XInput e Windows.Gaming.Input. Il puntatore è nascosto finché l'ultimo input vero è di un controller ed è visibile finché è di tastiera o mouse (`shared/input.cpp`).
- Altre funzioni possono forzare il puntatore nascosto con `input::hidePointer` (skip-start lo fa nella schermata del titolo).
- Il puntatore viene impostato su nessuno da un hook sul thread della finestra del gioco, dopo ogni `WM_SETCURSOR` (`pad_cursor.cpp`).
