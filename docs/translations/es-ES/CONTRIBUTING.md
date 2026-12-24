# Cómo contribuir

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · **Español (España)** · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Gracias por ayudar. Vice Patch es una sola DLL con correcciones y pequeños añadidos para el juego. Cada corrección vive en su propia carpeta, así que una contribución suele ser una carpeta y una línea en una lista.

## ¿Has visto algo mal en el juego?

No hace falta que escribas código. Si el juego se comporta mal y el parche podría arreglarlo, [abre un issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) con el formulario "Fix or feature suggestion". Di en qué parte del juego ocurre, qué ves y qué esperabas. Un vídeo o una captura ayudan, y también `VicePatch.log` si el parche está implicado.

## ¿Tienes una corrección?

Envía un pull request. Una corrección nueva es una carpeta en `src/features/<name>/` con un `README.md`, más una línea en `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) muestra cómo está organizado el código, y los pasos de abajo cubren el resto. Si no estás seguro de que la idea encaje, abre antes un issue y pregunta.

## Dónde va cada cambio

- **Una corrección o un pequeño añadido para el juego:** aquí, como carpeta de una función en `src/features/`.
- **Traducciones de la fila de salida:** aquí, en `src/features/exit-game/strings.cpp`. Solo el portugués (Brasil) y el inglés están contrastados con el texto del propio juego, así que se agradece la corrección de un hablante nativo que juegue en ese idioma.

## Antes de empezar

1. Mira los [issues abiertos](https://github.com/HexAbyss/vice-patch/issues). Si tu idea no está, abre uno y di qué piensas hacer.
2. Trabaja en una rama llamada `feat/...` o `fix/...`. No hagas commits en `main`.
3. Que el pull request sea pequeño y trate de una sola cosa.

## Lo que todo cambio debe respetar

- Solo sin conexión. Nada de aquí puede tocar el juego en línea.
- Una DLL, sin instalador ni archivos extra para el usuario. La instalación sigue siendo "copiar un archivo en `mods`".
- Nada de archivos del juego, claves ni recursos extraídos en el repositorio. Las capturas del parche funcionando están bien.
- Cada función tiene su propia carpeta con un `README.md`. El código que necesite una segunda función pasa a `src/shared/`; hasta entonces se queda en la función.
- Escribe el código, la documentación y los mensajes de commit en inglés.

## Compilar

Necesitas Visual Studio o las Build Tools con "Desktop development with C++". Desde la carpeta del repositorio:

```
build.bat
```

Genera `build\dist\VicePatch.dll`. Cópiala en la carpeta `mods` con el juego cerrado y prueba tu cambio en el juego. [docs/DEVELOPING.md](DEVELOPING.md) explica la organización del código.

## Abrir el pull request

- Di qué cambió y por qué, y cómo lo probaste. Si no lo ejecutaste en el juego, dilo.
- Enlaza el issue que cierra con `Closes #N`.
- Rellena la plantilla de pull request.

Un responsable lo revisa y lo fusiona. Por favor, no fusiones tu propio pull request.

## Probar

Un buen informe de pruebas es tan útil como un parche. Di qué versión del juego y del launcher usaste, qué hiciste y qué viste, y adjunta `VicePatch.log` (y `VicePatch.previous.log` si la ejecución en cuestión fue la anterior).

Al contribuir aceptas que tu trabajo se publique bajo la [licencia MIT](../../../LICENSE) y que sigues el [Código de conducta](CODE_OF_CONDUCT.md).
