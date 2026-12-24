# Ayuda

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · **Español (España)** · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Algo no funciona

1. Comprueba que `VicePatch.dll` está en la carpeta `mods` (en el launcher: **Mods > Open folder**) y que arrancaste el juego después de copiarla.
2. En el launcher, mira **Mods** y **Console**. El mod debe aparecer como cargado.
3. Abre `VicePatch.log`, junto a la DLL. Dice qué versión del juego encontró y en qué estado estaba el menú de pausa. Si no reconoce la versión, la DLL no hace nada a propósito.
4. Cierra el juego antes de sustituir la DLL. Windows mantiene el archivo bloqueado mientras el juego está en marcha.
5. Si el juego se cierra solo, no arranca o algo se ve mal, prueba una vez solo con Vice Patch: saca todos los demás mods de la carpeta `mods` (muévelos a otro sitio), deja `VicePatch.dll` y arranca el juego. Si funciona, vuelve a poner los otros mods de uno en uno, arrancando el juego cada vez, hasta que vuelva el problema. El último que hayas añadido es el que no se lleva bien con Vice Patch.

## Sigue sin funcionar

Abre un [informe de error](https://github.com/HexAbyss/vice-patch/issues/new/choose) y adjunta `VicePatch.log`, la versión de tu launcher y la de Vice Patch. Di qué otros mods usas y si el problema sigue con solo Vice Patch en la carpeta `mods` (paso 5 de arriba). Si has encontrado el mod con el que no se lleva bien, nómbralo: es lo que permite arreglarlo para todos.

## Otras preguntas

Las preguntas sobre qué corrige este parche o cómo se compila van a los [issues](https://github.com/HexAbyss/vice-patch/issues).
