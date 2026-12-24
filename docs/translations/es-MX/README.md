# Vice Patch

Correcciones y pequeños agregados en una sola DLL. Piensa en él como un parche no oficial: cada corrección vive en su propia carpeta y se puede leer por separado.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · **Español (México)** · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## Instalación

1. Descarga [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extráelo en la carpeta `mods` (en el launcher: **Mods > Open folder**). El zip trae `VicePatch.dll` y la licencia en la raíz, así que extráelo directamente en `mods`.
3. Inicia el juego.

Sin instalador, sin símbolo del sistema, sin carpetas extra. Para quitarlo, borra `VicePatch.dll`.

Las versiones posteriores pueden actualizarse solas: la DLL busca una versión nueva al iniciar el juego y, una vez que el juego cargó, muestra una página de pantalla completa que pregunta antes de instalar cualquier cosa. Para desactivarlo, apaga "Buscar al iniciar" en Actualizaciones, en la página Mods del menú de pausa; a partir de entonces no se hace ninguna solicitud. Los detalles están en [docs/UPDATING.md](UPDATING.md).

## Qué hace

- **Salir del juego:** una fila "Salir del juego" al final del menú de pausa, en el idioma del juego, con una pregunta de confirmación.
- **Página Mods:** una fila "Mods" arriba de "Salir del juego" abre una página como la de Ajustes del propio juego, con una pestaña por cada mod. La pestaña de Vice Patch quita los filtros de pantalla del juego y tiene el interruptor de la búsqueda de actualizaciones.
- **Filtros de pantalla:** la viñeta oscura, el tono amarillo verdoso, el grano de película, los efectos de lente y el espejismo de calor, cada uno reducido o desactivado desde la página Mods.
- **Saltar el inicio:** pasa sola la pantalla de título oscura.
- **Cursor con control:** cuando juegas con un control, el puntero del mouse deja de aparecer en el juego. Regresa al primer uso del teclado o del mouse.
- **Actualizaciones:** una página de pantalla completa te avisa dentro del juego cuando hay una versión nueva y la instala si aceptas. Tiene su propio selector de idioma.

[docs/FEATURES.md](FEATURES.md) describe cada función.

Vice Patch funciona con controles de Xbox y PlayStation (DualSense), además del teclado y el mouse. Un control de PlayStation no necesita Steam para moverse por las filas Mods y Salir del juego: Vice Patch lo lee a partir de lo que lee el propio juego.

## Registros

La DLL escribe `VicePatch.log` junto a ella y conserva el de la ejecución anterior como `VicePatch.previous.log`. Indican qué versión e idioma encontró, en qué estado estaba el menú de pausa y, en las líneas que empiezan con `diagnostic:`, la versión de Windows, los archivos de la carpeta mods (nombres y tamaños) y cuántos otros módulos hay cargados en el proceso del juego, con cuántos de ellos son de un tipo conocido por enganchar juegos. No se escriben nombres de carpetas, nombres de programas ni otros datos personales, y nada sale de tu computadora. Adjúntalos a un reporte de error y di qué otros mods usas. Si el juego se cierra o algo se ve mal, prueba una vez solo con `VicePatch.dll` en la carpeta `mods`. Si funciona, vuelve a poner los demás mods de uno en uno hasta encontrar el que no se lleva bien con él y dinos cuál es. Los pasos están en [SUPPORT.md](SUPPORT.md).

## Compilación

Visual Studio o las Build Tools con "Desktop development with C++" y después `build.bat`. La DLL queda en `build\dist\VicePatch.dll`. El código se explica en [docs/DEVELOPING.md](DEVELOPING.md).

Los autores de mods que quieran agregar una fila al menú de pausa pueden seguir [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md), para que las filas de distintos mods funcionen juntas.

## Cómo contribuir

¿Encontraste algo mal en el juego? Abre una issue. ¿Sabes cómo arreglarlo? Envía un pull request. Ambas cosas son bienvenidas, y [CONTRIBUTING.md](CONTRIBUTING.md) explica cómo. Consulta también [SUPPORT.md](SUPPORT.md) y [SECURITY.md](SECURITY.md). Todos los participantes siguen el [Código de Conducta](CODE_OF_CONDUCT.md).

## Licencia

MIT, consulta [LICENSE](../../../LICENSE).
