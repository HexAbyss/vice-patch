# Hilfe

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · **Deutsch** · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Etwas funktioniert nicht

1. Prüfe, ob `VicePatch.dll` im Ordner `mods` liegt (im Launcher: **Mods > Open folder**) und ob du das Spiel nach dem Kopieren gestartet hast.
2. Sieh im Launcher unter **Mods** und **Console** nach. Der Mod sollte als geladen erscheinen.
3. Öffne `VicePatch.log` neben der DLL. Dort steht, welche Spielversion gefunden wurde und in welchem Zustand das Pausenmenü war. Wird die Version nicht erkannt, tut die DLL absichtlich nichts.
4. Schließe das Spiel, bevor du die DLL ersetzt. Windows sperrt die Datei, solange das Spiel läuft.
5. Stürzt das Spiel ab, startet es nicht oder sieht etwas falsch aus, probiere es einmal nur mit Vice Patch: Nimm alle anderen Mods aus dem Ordner `mods` (verschiebe sie anderswohin), lass `VicePatch.dll` darin und starte das Spiel. Läuft es, lege die anderen Mods einzeln zurück und starte jedes Mal, bis das Problem wiederkehrt. Der zuletzt hinzugefügte verträgt sich nicht mit Vice Patch.

## Immer noch nicht gelöst

Eröffne einen [Fehlerbericht](https://github.com/HexAbyss/vice-patch/issues/new/choose) und häng `VicePatch.log`, deine Launcher-Version und deine Vice-Patch-Version an. Nenne die anderen Mods, die du nutzt, und ob das Problem auch nur mit Vice Patch im Ordner `mods` auftritt (Schritt 5 oben). Hast du den Mod gefunden, mit dem er sich nicht verträgt, nenne ihn: So lässt es sich für alle beheben.

## Andere Fragen

Fragen dazu, was dieser Patch behebt oder wie er gebaut wird, gehören in die [Issues](https://github.com/HexAbyss/vice-patch/issues).
