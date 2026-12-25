# Desarrollo

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · **Español (España)** · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## Organización

```
src
├── main.cpp          la entrada de la DLL y el bucle; no conoce ninguna función
├── features.cpp      la lista de funciones, una línea cada una
├── features.h
├── shared            código que usa más de una función
│   ├── devices.cpp
│   ├── diagnostic.cpp
│   ├── extenderrows.cpp
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── gamestart.cpp
│   ├── hook.cpp
│   ├── inifile.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── layered.h
│   ├── log.cpp
│   ├── pad.cpp
│   ├── palms.cpp
│   ├── palms_data.cpp
│   ├── pausehook.cpp
│   ├── pausemenu.cpp
│   ├── question.cpp
│   ├── settings.cpp
│   ├── texthook.cpp
│   ├── ui.cpp
│   ├── window.cpp
│   └── update        el actualizador: comprobar, descargar, sustituir archivos (sin dibujo)
└── features          una carpeta por corrección, cada una con su README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 las comprobaciones que ejecuta test.bat
scripts               sign-update.ps1, que firma una release
```

`main.cpp` arranca un hilo que llama una vez al `init` de cada función y después a su `tick` en un bucle. Una `Feature` es un nombre, un `init`, un `tick` y, opcionalmente, un `start`, un `busy` y una marca `first` (ver `src/shared/feature.h`). El arranque del juego tiene dos bloques: las funciones marcadas con `first` empiezan cuando el juego ha arrancado (`gamestart.cpp`) y las demás solo cuando ninguna de ellas está ya `busy`. Hoy el primer bloque es el actualizador y el pad cursor (el puntero tiene que seguir oculto sobre la página del actualizador). La entrada del juego se localiza y se le oculta en cuanto arranca, para que las páginas del primer bloque puedan impedir que el juego reaccione a ellas.

Para añadir una corrección, crea `src/features/<name>/`, escribe una `Feature` y añádela a `src/features.cpp`. `build.bat` compila cada carpeta por separado, así que los nombres de archivo pueden repetirse entre funciones. La única excepción a "cada carpeta por su cuenta" es `src/shared/update/`, que `build.bat` lista en su propia línea.

## Código compartido

| Archivo | Qué aporta |
|---|---|
| `game.cpp` | el estado del juego leído de la memoria |
| `window.cpp` | encontrar la ventana del juego y saber si está en primer plano |
| `devices.cpp` | el dispositivo de la última entrada real, averiguado por el propio mod: teclado y ratón mediante hooks de bajo nivel, mandos mediante XInput y Windows.Gaming.Input (PlayStation se distingue de Xbox por el fabricante) |
| `input.cpp` | el último dispositivo de entrada (teclado o ratón frente a mando, y qué mando) para las indicaciones y el puntero, a partir de `devices.cpp` |
| `pad.cpp` | botones del mando mediante SDL3 y XInput, para las teclas a las que responden nuestras pantallas |
| `inputblock.cpp` | ocultar la entrada al juego por todas las vías (la tabla del launcher, SDL, XInput, mensajes y consulta de teclado) y añadir botones de mando a lo que lee |
| `pausehook.cpp` | añadir filas a la lista de pausa del juego mientras la construye, distinguirlas de las de otros mods y detectar Aceptar sobre ellas (el método está en [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | pedir las dos filas de pausa a un extensor de scripts cuando hay uno cargado con filas propias |
| `texthook.cpp` | textos propios para las etiquetas del juego |
| `pausemenu.cpp` | qué fila de pausa está seleccionada y (en la vía alternativa) dibujar una fila como no seleccionada con el código del propio juego |
| `gamelang.cpp` | el idioma elegido en el juego, leído del texto del menú de pausa |
| `lastinput.cpp` | el byte que dice qué tipo de dispositivo se usó por última vez: solo se escribe, para que las indicaciones del juego sigan el dispositivo que encuentra `devices.cpp` |
| `gamestart.cpp` | cuándo ha arrancado el juego (se muestra el componente de HUD de la apertura, leído de la memoria del juego), lo que inicia los bloques de arranque, y si la apertura está en pantalla |
| `settings.cpp` | lo que eligió el jugador, en `hexabyss-update.ini` de la carpeta mods: el idioma, la oferta de la estrella y los números de cada mod |
| `inifile.cpp` | compone una sección de ese archivo con un título y una descripción sobre cada grupo de ajustes y una explicación después de cada valor, para que se pueda editar a mano (`setValue` conserva esa explicación al cambiar un valor); `src/settings_layout.cpp` lista los grupos de la sección de Vice Patch (una función que guarde ahí un ajuste nuevo añade su grupo) y `main.cpp` lo ejecuta una vez al inicio |
| `ui.cpp` | la fuente de títulos del juego, las indicaciones de la barra inferior y las teclas y botones que las responden |
| `question.cpp` | el panel de pregunta al estilo del juego, con sus respuestas, que usan Salir del juego y el actualizador |
| `layered.h` | colocar una ventana transparente sobre la disposición 1080p del juego y dibujar en ella |
| `palms.cpp`, `palms_data.cpp` | las siluetas de palmeras de las páginas a pantalla completa, a partir de dos máscaras |
| `update/` | encontrar una versión más nueva, verificar y sustituir archivos, y cómo los mods de un mismo proceso comparten la comprobación (ver [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | hooks (también sobre una función que otro mod ya ha interceptado, con varios mods instalando a la vez) y el registro |

## Compilar y probar

`build.bat` genera `build\dist\VicePatch.dll`. Cierra el juego, copia la DLL en su carpeta `mods` y arranca el juego. El registro es `VicePatch.log` junto a la DLL, y el de la ejecución anterior es `VicePatch.previous.log`.

`test.bat` compila y ejecuta las comprobaciones, que no necesitan el juego.

## Trampas

- `windows.h` define `near` y `small`; no los uses como nombres.
- Define `NOMINMAX` y usa `std::min` y `std::max` con GDI+.
- `__try` solo funciona en funciones pequeñas sin objetos de C++ que necesiten desenrollado.
- La disposición de memoria del juego sale de una sola versión. Si no se encuentra una tabla, la función lo registra y no hace nada.
- Otros mods interceptan las mismas funciones, a menudo en el mismo instante. Usa `hook::installOrChain`, que lee los primeros bytes una vez y solo escribe si siguen igual, y no cuentes con el orden en que se ejecutan los hooks.
- Las filas añadidas a la lista de pausa se localizan por su etiqueta, nunca por un puesto en la lista: otros mods también añaden filas, antes y después.
