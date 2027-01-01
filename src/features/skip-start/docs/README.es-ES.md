# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · **Español (España)** · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

El juego se abre en una pantalla oscura con dos indicaciones abajo (el selector de cuenta y "Player") y no hace nada hasta que el jugador pulsa un botón. Esta función pulsa el botón por el jugador.

Esta función empieza cuando la página del actualizador se ha cerrado. Usa `shared/gamestart.cpp` para comprobar el HUD del título, el foco de la ventana y el estado de pausa. El juego ignora la entrada durante los primeros segundos, así que lo reintenta cada medio segundo mientras el título está en pantalla, hasta 120 intentos. El puntero permanece oculto en esa pantalla.

Cuando la tabla de entrada del launcher está disponible y hay un mando conectado, `inputblock::press` añade A a la lectura del mando para que el juego empiece en modo mando. En caso contrario, la función usa `SendInput` para pulsar Mayús. En los launchers nativos con TrueKeys cargado, pulsa Intro en su lugar. Las asignaciones de menú habituales de TrueKeys convierten Intro y el clic izquierdo en Espacio, que acepta el perfil. Una asignación personalizada de Intro puede cambiar ese comportamiento.

El camino de teclado comprueba que la ventana del juego siga en primer plano antes de enviar una tecla. Intro espera a que se suelten Intro, Alt, Ctrl, Mayús y las teclas Windows para no activar un atajo.

Un launcher que crea su propio programa de Windows a partir del juego puede pasar esta pantalla por su cuenta, antes de que ningún jugador tenga mando, y el juego puede decir entonces que el mando está desconectado. La DLL lo desactiva al cargarse (`src/main.cpp`), así que solo esta función pasa la pantalla. La primera carga más rápida de ese launcher se desactiva también.

Las indicaciones del propio juego siguen el dispositivo que encuentra `shared/devices.cpp`: `shared/input.cpp` lo escribe, como teclado, Xbox o PlayStation, en el byte donde el launcher guarda el último tipo de entrada (`shared/lastinput.cpp`, localizado en tiempo de ejecución por su patrón de código). Si el byte no se encuentra, el registro lo dice.
