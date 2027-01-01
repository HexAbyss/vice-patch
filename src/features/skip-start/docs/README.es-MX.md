# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · **Español (México)** · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

El juego abre en una pantalla oscura con dos indicaciones abajo (el selector de cuenta y "Player") y no hace nada hasta que el jugador presiona un botón. Esta función presiona el botón por el jugador.

Esta función empieza cuando la página del actualizador ya se cerró. Usa `shared/gamestart.cpp` para revisar el HUD del título, el foco de la ventana y el estado de pausa. El juego ignora la entrada durante los primeros segundos, así que lo vuelve a intentar cada medio segundo mientras el título está en pantalla, hasta 120 intentos. El puntero se queda oculto en esa pantalla.

Cuando la tabla de entrada del launcher está disponible y hay un control conectado, `inputblock::press` agrega A a la lectura del control para que el juego empiece en modo control. Si no, la función usa `SendInput` para presionar Shift. En los launchers nativos con TrueKeys cargado, presiona Enter en su lugar. Las asignaciones de menú estándar de TrueKeys convierten Enter y el clic izquierdo en la barra espaciadora, que acepta el perfil. Una asignación personalizada de Enter puede cambiar ese comportamiento.

El camino de teclado revisa que la ventana del juego siga al frente antes de enviar una tecla. Enter espera a que se suelten Enter, Alt, Ctrl, Shift y las teclas Windows para no activar un atajo.

Un launcher que crea su propio programa de Windows a partir del juego puede pasar esta pantalla por su cuenta, antes de que algún jugador tenga control, y entonces el juego puede decir que el control está desconectado. La DLL lo desactiva al cargarse (`src/main.cpp`), así que solo esta función pasa la pantalla. La primera carga más rápida de ese launcher también se desactiva.

Las indicaciones del propio juego siguen el dispositivo que encuentra `shared/devices.cpp`: `shared/input.cpp` lo escribe, como teclado, Xbox o PlayStation, en el byte donde el launcher guarda el último tipo de entrada (`shared/lastinput.cpp`, encontrado en tiempo de ejecución por su patrón de código). Si no se encuentra el byte, el registro lo dice.
