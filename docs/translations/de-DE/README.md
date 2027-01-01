# Vice Patch

Korrekturen und kleine Ergänzungen in einer einzigen DLL. Stell es dir als inoffiziellen Patch vor: Jede Korrektur liegt in einem eigenen Ordner und lässt sich für sich lesen.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · **Deutsch** · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## Installation

1. Lade [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip) herunter.
2. Entpacke es in den Ordner `mods` (im Launcher: **Mods > Open folder**). Das Zip enthält `VicePatch.dll` und die Lizenz auf oberster Ebene, entpacke es also direkt in `mods`.
3. Starte das Spiel.

Kein Installationsprogramm, keine Eingabeaufforderung, kein zusätzlicher Ordner. Zum Entfernen lösche `VicePatch.dll`.

Spätere Versionen können sich selbst aktualisieren: Die DLL sucht beim Spielstart nach einer neuen Version und zeigt, sobald das Spiel geladen ist, eine Vollbildseite, die vor jeder Installation nachfragt. Zum Abschalten deaktiviere „Beim Start prüfen“ unter Updates auf der Mods-Seite im Pausenmenü; danach wird keine Anfrage mehr gestellt. Die Einzelheiten stehen in [docs/UPDATING.md](UPDATING.md).

## Was es macht

- **Spiel beenden:** eine Zeile „Spiel beenden“ am Ende des Pausenmenüs, in der Sprache des Spiels, die den Bildschirm des Spiels öffnet: speichern und beenden, abbrechen oder ohne Speichern beenden (gedrückt halten). Nennt der Launcher seinen Datenordner, prüft „Speichern und beenden“ vor dem Schließen, ob dort ein neuer automatischer Spielstand liegt.
- **Mods-Seite:** eine Zeile „Mods“ über „Spiel beenden“ öffnet den Einstellungsbildschirm des Spiels mit einem Reiter für Vice Patch, der die Bildschirmfilter des Spiels ausschaltet und den Schalter für die Update-Prüfung enthält.
- **Bildschirmfilter:** die dunkle Vignette, der gelbgrüne Farbstich, das Filmkorn, die Linseneffekte und das Hitzeflimmern, jeweils auf der Mods-Seite abgeschwächt oder ausgeschaltet.
- **Start überspringen:** geht von selbst über den dunklen Titelbildschirm hinaus. Bei nativen Launchern mit geladenem TrueKeys drückt die Tastatur-Ausweichlösung die Eingabetaste, um das Profil anzunehmen. Ein nutzbarer Controller hat weiterhin Vorrang.
- **Mauszeiger beim Controller:** Wenn du mit einem Controller spielst, erscheint der Mauszeiger nicht mehr im Spiel. Er kommt bei der ersten Eingabe mit Tastatur oder Maus zurück.
- **Vibration:** Mit einem Controller beantworten die eigenen Bildschirme des Mods jede Bewegung und jede Auswahl mit einem kurzen Impuls.
- **Updates:** eine Vollbildseite meldet dir im Spiel eine neue Version und installiert sie, wenn du zustimmst. Sie hat eine eigene Sprachauswahl.

[docs/FEATURES.md](FEATURES.md) beschreibt jede Funktion.

Vice Patch prüft, ob die Zeile Einstellungen im Pausenmenü vorhanden ist, bevor es Mods und Spiel beenden hinzufügt. So erscheinen Beschreibungen und Artikelzähler in Läden nicht mehrfach, wenn Vice Patch die Zeilen selbst hinzufügt.

Vice Patch funktioniert mit Xbox- und PlayStation-Controllern (DualSense) sowie mit Tastatur und Maus. Ein PlayStation-Controller braucht kein Steam, um sich durch die Zeilen Mods und Spiel beenden zu bewegen: Vice Patch liest ihn aus dem, was das Spiel selbst liest. Das gilt auch für einen Launcher, der aus dem Spiel ein eigenes Windows-Programm erzeugt. Ein solcher Launcher kann auch den Titelbildschirm selbst überspringen oder eine eigene Zeile zum Beenden hinzufügen. Vice Patch schaltet beides beim Laden ab, damit jedes nur einmal passiert. Das schnellere erste Laden des Launchers wird mit dem ersten abgeschaltet.

## Protokolle

Die DLL schreibt `VicePatch.log` neben sich und behält das vom vorherigen Lauf als `VicePatch.previous.log`. Darin steht, welche Version und Sprache gefunden wurden, in welchem Zustand das Pausenmenü war und, in Zeilen mit `diagnostic:` am Anfang, die Windows-Version, die Dateien im Ordner mods (Namen und Größen) und wie viele andere Module im Spielprozess geladen sind, davon wie viele zu einer Art gehören, die sich bekanntermaßen in Spiele einhängt. Es werden keine Ordnernamen, Programmnamen oder andere persönliche Daten geschrieben, und nichts verlässt deinen Computer. Hänge die Protokolle an einen Fehlerbericht an und nenne deine anderen Mods. Wenn das Spiel abstürzt oder etwas falsch aussieht, probiere es einmal nur mit `VicePatch.dll` im Ordner `mods`. Klappt das, lege die anderen Mods einzeln zurück, bis du den findest, der sich nicht damit verträgt, und sag uns, welcher es ist. Die Schritte stehen in [SUPPORT.md](SUPPORT.md).

## Bauen

Visual Studio oder die Build Tools mit „Desktop development with C++“, dann `build.bat`. Die DLL liegt unter `build\dist\VicePatch.dll`. Der Code wird in [docs/DEVELOPING.md](DEVELOPING.md) erklärt.

Mod-Autoren, die dem Pausenmenü eine Zeile hinzufügen wollen, können [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md) folgen, damit die Zeilen verschiedener Mods zusammen funktionieren.

## Mitmachen

Ist dir im Spiel etwas Fehlerhaftes aufgefallen? Eröffne ein Issue. Weißt du, wie man es behebt? Schick einen Pull Request. Beides ist willkommen, und [CONTRIBUTING.md](CONTRIBUTING.md) erklärt, wie es geht. Siehe auch [SUPPORT.md](SUPPORT.md) und [SECURITY.md](SECURITY.md). Alle Beteiligten halten sich an den [Verhaltenskodex](CODE_OF_CONDUCT.md).

## Lizenz

MIT, siehe [LICENSE](../../../LICENSE).
