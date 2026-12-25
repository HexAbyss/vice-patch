# Entwickeln

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · **Deutsch** · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## Aufbau

```
src
├── main.cpp          Einstieg der DLL und die Schleife; kennt keine Funktion
├── features.cpp      die Liste der Funktionen, je eine Zeile
├── features.h
├── shared            Code, den mehr als eine Funktion nutzt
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
│   └── update        der Updater: prüfen, herunterladen, Dateien ersetzen (kein Zeichnen)
└── features          ein Ordner je Behebung, jeder mit eigener README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 die Prüfungen, die test.bat ausführt
scripts               sign-update.ps1, das ein Release signiert
```

`main.cpp` startet einen Thread, der einmal `init` jeder Funktion aufruft und dann ihr `tick` in einer Schleife. Eine `Feature` ist ein Name, ein `init`, ein `tick` und optional ein `start`, ein `busy` und ein Kennzeichen `first` (siehe `src/shared/feature.h`). Der Spielstart hat zwei Blöcke: Die mit `first` markierten Funktionen beginnen, wenn das Spiel gestartet ist (`gamestart.cpp`), die übrigen erst, wenn keine davon mehr `busy` ist. Heute besteht der erste Block aus dem Updater und dem pad cursor (der Zeiger muss über der Seite des Updaters verborgen bleiben). Die Eingaben des Spiels werden gefunden und vor ihm verborgen, sobald es gestartet ist, damit die Seiten des ersten Blocks verhindern können, dass das Spiel auf sie reagiert.

Um eine Behebung hinzuzufügen, lege `src/features/<name>/` an, schreibe eine `Feature` und trage sie in `src/features.cpp` ein. `build.bat` übersetzt jeden Ordner für sich, Dateinamen dürfen sich also zwischen Funktionen wiederholen. Die einzige Ausnahme von „jeder Ordner für sich“ ist `src/shared/update/`, das `build.bat` in einer eigenen Zeile aufführt.

## Gemeinsamer Code

| Datei | Was sie bietet |
|---|---|
| `game.cpp` | der aus dem Speicher gelesene Zustand des Spiels |
| `window.cpp` | das Spielfenster finden und ob es im Vordergrund ist |
| `devices.cpp` | das Gerät der letzten echten Eingabe, vom Mod selbst ermittelt: Tastatur und Maus über Low-Level-Hooks, Controller über XInput und Windows.Gaming.Input (PlayStation wird am Hersteller von Xbox unterschieden) |
| `input.cpp` | das letzte Eingabegerät (Tastatur oder Maus gegen Controller, und welcher Controller) für Tastenhinweise und Zeiger, aus `devices.cpp` |
| `pad.cpp` | Controllertasten aus SDL3 und XInput, für die Tasten, auf die unsere Bildschirme reagieren |
| `inputblock.cpp` | Eingaben auf jedem Weg vor dem Spiel verbergen (Tabelle des Launchers, SDL, XInput, Tastaturnachrichten und Abfrage) und Controllertasten zu dem hinzufügen, was es liest |
| `pausehook.cpp` | Zeilen zur Pausenliste des Spiels hinzufügen, während es sie baut, sie von Zeilen anderer Mods unterscheiden und Bestätigen darauf bemerken (die Methode steht in [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | die zwei Pausenzeilen bei einem Script-Extender anfragen, wenn einer mit eigenen Zeilen geladen ist |
| `texthook.cpp` | eigene Texte für die Beschriftungen des Spiels |
| `pausemenu.cpp` | welche Pausenzeile ausgewählt ist und (für die Ersatzlösung) eine Zeile mit dem Code des Spiels als nicht ausgewählt zeichnen |
| `gamelang.cpp` | die im Spiel eingestellte Sprache, aus dem Text des Pausenmenüs gelesen |
| `lastinput.cpp` | das Byte, das sagt, welche Art Gerät zuletzt benutzt wurde: wird nur geschrieben, damit die Tastenhinweise des Spiels dem von `devices.cpp` gefundenen Gerät folgen |
| `gamestart.cpp` | wann das Spiel gestartet ist (die HUD-Komponente des Startbildschirms ist sichtbar, aus dem Speicher des Spiels gelesen), was die Startblöcke beginnt, und ob der Startbildschirm läuft |
| `settings.cpp` | was der Spieler gewählt hat, in `hexabyss-update.ini` im Ordner mods: die Sprache, das Stern-Angebot und die Zahlen jedes Mods |
| `inifile.cpp` | baut einen Abschnitt dieser Datei mit Titel und Beschreibung über jeder Einstellungsgruppe und einer Erklärung hinter jedem Wert auf, damit man sie von Hand bearbeiten kann (`setValue` behält die Erklärung, wenn sich ein Wert ändert); `src/settings_layout.cpp` führt die Gruppen des Abschnitts Vice Patch auf (eine Funktion, die dort eine neue Einstellung ablegt, ergänzt ihre Gruppe), und `main.cpp` führt es einmal beim Start aus |
| `ui.cpp` | die Überschriftenschrift des Spiels, die Aufforderungen der unteren Leiste und die Tasten, die sie beantworten |
| `question.cpp` | das Fragefeld im Stil des Spiels mit seinen Antworten, genutzt von Spiel beenden und dem Updater |
| `layered.h` | ein transparentes Fenster über das 1080p-Layout des Spiels legen und hineinzeichnen |
| `palms.cpp`, `palms_data.cpp` | die Palmensilhouetten der Vollbildseiten, aus zwei Masken |
| `update/` | ein neueres Release finden, Dateien prüfen und ersetzen, und wie sich Mods in einem Prozess die Prüfung teilen (siehe [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | Hooks (auch auf eine Funktion, die ein anderer Mod schon gehookt hat, wenn mehrere Mods gleichzeitig installieren) und das Protokoll |

## Bauen und ausprobieren

`build.bat` erzeugt `build\dist\VicePatch.dll`. Schließe das Spiel, kopiere die DLL in seinen Ordner `mods` und starte das Spiel. Das Protokoll ist `VicePatch.log` neben der DLL, das vom Lauf davor ist `VicePatch.previous.log`.

`test.bat` baut und startet die Prüfungen, die das Spiel nicht brauchen.

## Stolperfallen

- `windows.h` definiert `near` und `small`; benutze sie nicht als Namen.
- Definiere `NOMINMAX` und nutze `std::min` und `std::max` mit GDI+.
- `__try` funktioniert nur in kleinen Funktionen ohne C++-Objekte, die abgewickelt werden müssen.
- Das Speicherlayout des Spiels stammt aus einer einzigen Version. Wird eine Tabelle nicht gefunden, protokolliert die Funktion das und tut nichts.
- Andere Mods hooken dieselben Funktionen, oft im selben Moment. Nutze `hook::installOrChain`, das die ersten Bytes einmal liest und nur schreibt, wenn sie unverändert sind, und verlass dich nicht auf die Reihenfolge der Hooks.
- Zur Pausenliste hinzugefügte Zeilen werden an ihrer Beschriftung gefunden, nie an einem Platz in der Liste: Andere Mods fügen auch Zeilen hinzu, davor und danach.
