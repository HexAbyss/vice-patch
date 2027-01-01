# Funciones

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · **Español (México)** · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Todo lo que hace Vice Patch, una sección por función. Cada función tiene además un README en su carpeta de `src/features/` con los detalles de cómo trabaja.

| Función | Qué hace |
|---|---|
| [Salir del juego](#salir-del-juego) | una fila "Salir del juego" al final del menú de pausa |
| [Página Mods](#página-mods) | una fila "Mods" arriba de Salir y una página con los ajustes de cada mod |
| [Filtros de pantalla](#filtros-de-pantalla) | quita la viñeta, el tono de color, el grano, los efectos de lente y el espejismo de calor del juego |
| [Saltar el inicio](#saltar-el-inicio) | pasa sola la pantalla de título oscura |
| [Puntero con control](#puntero-con-control) | oculta el puntero del mouse mientras se usa un control |
| [Vibración](#vibración) | el control responde a lo que haces en las pantallas de Vice Patch |

El mod lee el idioma configurado en el juego, así que la fila Salir del juego y su pantalla de salida lo siguen. Si ese ajuste no se puede leer, el idioma se deduce de las palabras del menú de pausa.

## Salir del juego

El menú de pausa no tiene forma de salir del juego. Esto agrega una fila al final de la lista, después de Mods.

- Selecciónala bajando desde Mods o subiendo desde Mapa, con la cruceta, el stick o las flechas. También sirve un clic.
- El resaltado del propio juego deja la fila donde estaba, así que solo una fila se ve seleccionada.
- Confirmar abre el aviso a pantalla completa del propio juego, con "Guardar y salir", "Cancelar" y "Salir sin guardar". La última hay que mantenerla presionada, así que un toque no hace nada. Cancelar regresa al menú de pausa, y salir cierra la ventana del juego como su botón de cerrar.
- "Guardar y salir" solo cierra el juego cuando la nueva partida guardada ya se comprobó en el disco; donde no se encuentra ninguna carpeta de partidas, cuando el juego termina de guardar. Si el guardado no se confirma, el juego sigue abierto y la pantalla ofrece reintentar, cancelar o salir sin guardar.
- Cuando no se puede usar la pantalla del juego, Vice Patch dibuja su propia pregunta de sí o no. Sus indicaciones muestran letras de Xbox, símbolos de PlayStation o teclas, según lo último que usaste, y mientras está abierta el juego no recibe entrada.

Detalles: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.es-MX.md).

## Saltar el inicio

El juego abre en una pantalla oscura y espera un botón. El parche sabe por la memoria del juego que esa apertura está en pantalla y presiona el botón por ti, primero con el control y con una tecla como alternativa: Shift, o Enter en los launchers nativos con TrueKeys. Después, el juego muestra las indicaciones del dispositivo que tienes (control de PlayStation o de Xbox).

Detalles: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.es-MX.md).

## Puntero con control

El puntero del mouse se queda en pantalla mientras juegas con un control. Se oculta con la primera entrada del control y regresa con la primera entrada de teclado o mouse. En la pantalla de título también se queda oculto, sin importar el dispositivo.

Detalles: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.es-MX.md).

## Página Mods

Una fila "Mods" queda arriba de "Salir del juego" al final del menú de pausa. Confirmarla (o hacer clic) abre la propia pantalla de Ajustes del juego con una sola pestaña, Vice Patch: los filtros de pantalla y, debajo, "Buscar al iniciar" (Actualizaciones).

- El juego dibuja y maneja esta pantalla como el resto de los Ajustes, con la nota de la fila seleccionada y las indicaciones de los botones. Los textos están en el idioma del juego.
- El botón del juego que restaura el valor predeterminado regresa la fila seleccionada, y el que restaura todo regresa todas: los filtros en 10 (el del juego) y la búsqueda de actualizaciones activada. Los ajustes del juego no se tocan.
- Las elecciones se guardan al momento en `hexabyss-update.ini`, que explica cada una en comentarios por si prefieres editarlo a mano.
- Cuando no se puede usar la pantalla del juego (por ejemplo, después de una actualización del juego), Vice Patch dibuja una página propia con el mismo estilo y los mismos ajustes. En ella, los botones superiores o Q y E cambian de mod, el botón o la tecla X regresa la fila a su valor predeterminado, y Atrás cierra la página.

Detalles: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.es-MX.md).

## Filtros de pantalla

El juego pone una viñeta oscura en los bordes y la parte de arriba de la pantalla, un tono cálido amarillo verdoso sobre la imagen y, en algunos efectos, grano, franjas y distorsión de lente y espejismo de calor sobre el suelo caliente. Cada uno tiene un deslizador en la pestaña de Vice Patch de la página Mods: 0 lo quita, 10 deja el del juego (el valor predeterminado). La elección se recuerda.

Detalles: [src/features/filters/README.md](../../../src/features/filters/docs/README.es-MX.md).

## Vibración

Cuando juegas con un control, las pantallas propias de Vice Patch responden con un pulso corto de sus motores.

- Página Mods, cuando la dibuja el propio mod: un pulso al abrirse, en cada movimiento entre filas, en cada cambio de valor y al regresar. L1 (LB) se siente en el lado izquierdo del control y R1 (RB) en el derecho.
- Salir del juego: un pulso cuando se abre la pantalla de salida y en cada elección, y otro si el guardado no se confirma.
- Página de actualización: un pulso doble cuando aparece, un pulso en cada elección y uno al final que indica si la actualización funcionó.
- El teclado y el mouse nunca hacen vibrar el control, y no hay ningún ajuste para desactivar la vibración.
- Está pensada para controles Xbox, DualSense, DualSense Edge y DualShock 4, por USB o Bluetooth. Hasta ahora se ha probado en un DualSense por USB.

Detalles: [DEVELOPING.md](DEVELOPING.md).
