# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · **Español (España)** · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

El puntero del ratón se queda en pantalla mientras se usa un mando. Esta función lo oculta con la primera entrada del mando y lo vuelve a mostrar con la primera entrada de teclado o ratón, igual que el juego ya cambia sus indicaciones entre mando y teclado.

- El dispositivo viene de `shared/devices.cpp`, que observa directamente la entrada real: el teclado y el ratón mediante hooks de bajo nivel (la entrada que inyecta otro programa, como el ratón que el launcher genera con el stick en el mapa, no cuenta), y los mandos mediante XInput y Windows.Gaming.Input. El puntero se oculta mientras la última entrada real sea de un mando y se muestra mientras sea del teclado o del ratón (`shared/input.cpp`).
- Otras funciones pueden forzar el puntero oculto con `input::hidePointer` (skip-start lo hace en la pantalla de título).
- El puntero se deja en ninguno con un hook en el hilo de la ventana del juego, después de cada `WM_SETCURSOR` (`pad_cursor.cpp`).
