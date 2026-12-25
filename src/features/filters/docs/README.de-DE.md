# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · **Deutsch** · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Entfernt die Bildschirmfilter des Spiels: die dunkle Vignette, den gelbgrünen Farbstich, das Filmkorn, die Linseneffekte (Farbsäume und Verzerrung) und das Hitzeflimmern. Jeder behält einen Anteil des spieleigenen Filters, von 0 (aus) bis 100 (der des Spiels, Standard).

- Der Timecycle des Spiels liefert in jedem Bild ein Array von Floats und wendet darauf seine Modifikatoren an. Ein Hook auf diese Aktualisierung führt den Code des Spiels aus und hält dann jeden Wert eines Filters auf seinem neutralen Wert, oder auf dem neutralen Wert plus dem behaltenen Anteil dessen, was das Spiel gegeben hat (`filters.cpp`). Ein nur abgeschwächter Filter folgt so weiter dem Wetter.
- Die Werte werden über den joaat-Hash ihrer Namen in der Namenstabelle des Spiels gefunden (26 Werte in 5 Filtern). Die Werte jedes Filters stehen in `kVars`.
- Die Adressen sind die der unterstützten Version; die ersten Bytes der Funktion werden vor dem Setzen des Hooks geprüft, und der Hook wird nicht installiert, solange die Namenstabelle leer ist. Ohne Übereinstimmung tun die Filter nichts. Auch eine Funktion, die ein anderer Mod schon gehookt hat, zählt: Der Hook der Filter wird davorgesetzt, und beide laufen.
- Die Auswahl steht im Abschnitt `[Vice Patch]` von `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` und `heatHaze`, jeweils eine Zahl von 0 bis 100. Hinter jedem Wert steht eine Notiz, was er bewirkt, die Datei lässt sich also von Hand bearbeiten: Zahl ändern und das Spiel neu starten, oder die Schieberegler auf der Mods-Seite benutzen.
