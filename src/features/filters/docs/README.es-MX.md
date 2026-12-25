# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · **Español (México)** · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Quita los filtros de pantalla del juego: la viñeta oscura, el tono amarillo verdoso, el grano de película, los efectos de lente (franjas de color y distorsión) y el espejismo de calor. Cada uno conserva una parte del filtro del propio juego, de 0 (apagado) a 100 (el del juego, el valor predeterminado).

- El timecycle del juego entrega en cada cuadro un arreglo de floats y aplica sus modificadores encima. Un hook en esa actualización ejecuta el código del propio juego y luego mantiene cada valor de un filtro en su valor neutro, o en el neutro más la parte conservada de lo que dio el juego (`filters.cpp`). Así, un filtro que solo se atenúa sigue acompañando al clima.
- Los valores se encuentran por el hash joaat de sus nombres en la tabla de nombres del propio juego (26 valores en 5 filtros). Los valores de cada filtro están listados en `kVars`.
- Las direcciones son las de la versión compatible; los primeros bytes de la función se revisan antes de poner el hook, y el hook no se instala mientras la tabla de nombres esté vacía. Sin coincidencia, los filtros no hacen nada. También cuenta una función que otro mod ya haya enganchado: el hook de los filtros se coloca delante de ese, y se ejecutan los dos.
- Las elecciones se guardan en la sección `[Vice Patch]` de `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` y `heatHaze`, cada uno un número de 0 a 100. Cada uno tiene una nota después del valor que dice qué hace, así que el archivo se puede editar a mano: cambia el número y reinicia el juego, o usa los deslizadores de la página Mods.
