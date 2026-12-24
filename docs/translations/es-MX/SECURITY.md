# Seguridad

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · **Español (México)** · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch es una DLL que corre dentro del proceso del juego, así que una falla en ella puede importar. Por favor, repórtala en privado.

## Cómo reportar

Usa **Security > Report a vulnerability** en la página de GitHub de este repositorio. No abras un issue público para esto. Di qué encontraste, cómo reproducirlo y qué versión usaste.

Un responsable contestará en cuanto pueda y te dirá qué está planeado. Es un proyecto pequeño, así que no hay un tiempo fijo de respuesta.

## Qué entra en el alcance

- El código de este repositorio (`src/` y el script de compilación).
- Lo que la DLL le hace al proceso del juego: la memoria que lee y escribe, la entrada que inyecta y la ventana que dibuja.

## Cuidarte como usuario

- Descarga solo de las releases de este repositorio o compílalo tú.
- Instala solo otros mods en los que confíes. Corren dentro del juego, igual que este.
- El parche es solo para jugar sin conexión.
