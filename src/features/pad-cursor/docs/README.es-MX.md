# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · **Español (México)** · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

El puntero del mouse se queda en pantalla mientras se usa un control. Esta función lo oculta con la primera entrada del control y lo vuelve a mostrar con la primera entrada de teclado o mouse, igual que el juego ya cambia sus indicaciones entre control y teclado.

- El dispositivo viene de `shared/devices.cpp`, que observa directamente la entrada real: el teclado y el mouse mediante hooks de bajo nivel (la entrada que inyecta otro programa, como el mouse que el launcher genera con el stick en el mapa, no cuenta), y los controles mediante XInput y Windows.Gaming.Input. El puntero se oculta mientras la última entrada real sea de un control y se muestra mientras sea del teclado o del mouse (`shared/input.cpp`).
- Otras funciones pueden forzar el puntero oculto con `input::hidePointer` (skip-start lo hace en la pantalla de título).
- El puntero se deja en ninguno con un hook en el hilo de la ventana del juego, después de cada `WM_SETCURSOR` (`pad_cursor.cpp`).
