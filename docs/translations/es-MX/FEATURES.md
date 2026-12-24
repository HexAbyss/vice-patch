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

El idioma del juego se lee del texto de su propio menú de pausa, así que la fila Salir del juego y su pregunta siguen el idioma elegido en el juego.

## Salir del juego

El menú de pausa no tiene forma de salir del juego. Esto agrega una fila al final de la lista, después de Mods.

- Selecciónala bajando desde Mods o subiendo desde Mapa, con la cruceta, el stick o las flechas. También sirve un clic.
- El resaltado del propio juego deja la fila donde estaba, así que solo una fila se ve seleccionada.
- Confirmar abre una pregunta al estilo de las de guardar y cargar del juego. Sí cierra la ventana del juego como su botón de cerrar; No regresa al menú.
- Las indicaciones muestran letras de Xbox, símbolos de PlayStation o teclas, según lo último que usaste.
- Mientras la pregunta está abierta el juego no recibe entrada, así que contestar no presiona también un botón del menú.

Detalles: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.es-MX.md).

## Saltar el inicio

El juego abre en una pantalla oscura y espera un botón. El parche sabe por la memoria del juego que esa apertura está en pantalla y presiona el botón por ti, primero con el control y con Shift como alternativa. Después, el juego muestra las indicaciones del dispositivo que tienes (control de PlayStation o de Xbox).

Detalles: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.es-MX.md).

## Puntero con control

El puntero del mouse se queda en pantalla mientras juegas con un control. Se oculta con la primera entrada del control y regresa con la primera entrada de teclado o mouse. En la pantalla de título también se queda oculto, sin importar el dispositivo.

Detalles: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.es-MX.md).

## Página Mods

Una fila "Mods" queda arriba de "Salir del juego" al final del menú de pausa. Confirmarla (o hacer clic) abre una página hecha como la de Ajustes del juego: los mods son las pestañas de arriba, los ajustes del mod seleccionado son las filas de la izquierda y a la derecha hay una nota sobre la fila seleccionada.

- Arriba y abajo cambian de fila, izquierda y derecha cambian un valor (si mantienes, se repiten), los botones superiores o Q y E cambian de mod, el botón o la tecla X regresa la fila a su valor predeterminado, y Atrás cierra la página.
- Todo se puede usar también con clic. La página tiene deslizadores, interruptores, elecciones y botones de opción, al estilo del juego.
- La pestaña de Vice Patch tiene los filtros de pantalla y, debajo, "Buscar al iniciar" (Actualizaciones). Las elecciones se guardan en `hexabyss-update.ini`, que explica cada una en comentarios por si prefieres editarlo a mano.
- La página está en el idioma del juego y cubre el menú de pausa mientras está abierta; el juego no recibe entrada mientras tanto.

Detalles: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.es-MX.md).

## Filtros de pantalla

El juego pone una viñeta oscura en los bordes y la parte de arriba de la pantalla, un tono cálido amarillo verdoso sobre la imagen y, en algunos efectos, grano, franjas y distorsión de lente y espejismo de calor sobre el suelo caliente. Cada uno tiene un deslizador en la pestaña de Vice Patch de la página Mods: 0 lo quita, 10 deja el del juego (el valor predeterminado). La elección se recuerda.

Detalles: [src/features/filters/README.md](../../../src/features/filters/docs/README.es-MX.md).
