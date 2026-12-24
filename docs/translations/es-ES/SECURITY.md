# Seguridad

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · **Español (España)** · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch es una DLL que se ejecuta dentro del proceso del juego, así que un fallo en ella puede importar. Por favor, comunícalo en privado.

## Cómo informar

Usa **Security > Report a vulnerability** en la página de GitHub de este repositorio. No abras un issue público para esto. Di qué has encontrado, cómo reproducirlo y qué versión usaste.

Un responsable responderá en cuanto pueda y te dirá qué está previsto. Es un proyecto pequeño, así que no hay un plazo fijo de respuesta.

## Qué entra en el alcance

- El código de este repositorio (`src/` y el script de compilación).
- Lo que la DLL hace con el proceso del juego: la memoria que lee y escribe, la entrada que inyecta y la ventana que dibuja.

## Protegerte como usuario

- Descarga solo desde las releases de este repositorio o compílalo tú.
- Instala solo otros mods en los que confíes. Se ejecutan dentro del juego, como este.
- El parche es solo para jugar sin conexión.
