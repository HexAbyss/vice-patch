# Aktualisieren

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · **Deutsch** · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

Ab der Version nach 0.1.0-alpha kann sich die DLL aus dem Spiel heraus selbst aktualisieren. Sie fragt vorher und startet das Spiel nie neu.

## Was du siehst

Beim Start des Spiels sucht die DLL nach einem neueren Release, bevor irgendetwas anderes des Mods läuft. Das Manifest wird im Hintergrund geholt, während das Spiel lädt, die Seite erscheint also, falls es eine gibt, sobald der Startbildschirm des Spiels zu sehen ist. Gibt es eine, erscheint eine Vollbildseite über dem Titelbildschirm, links die Mods mit Update, rechts Einzelheiten und Versionshinweise des gewählten. Skip-start und die anderen Behebungen warten auf deine Antwort:

- **Alles aktualisieren** lädt die neuen Dateien herunter und setzt sie ein. Die Zeile jedes Mods zeigt während der Installation einen Balken, danach ein Häkchen oder ein Ausrufezeichen, und du kannst solange zwischen den Mods wechseln. Danach schließt **Spiel schließen** das Spiel, damit die neue Version geladen wird, und **Weiterspielen** kehrt ins bereits geladene Spiel zurück.
- **Später** schließt die Seite und fragt einen Tag lang nicht erneut.

Die Seite lässt sich mit Tastatur, Controller oder Maus bedienen, und das Spiel sieht keine Eingaben, solange sie offen ist. Unten links wechselt eine Leiste mit Sprachreitern (Pfeile links und rechts, LB und RB am Controller oder ein Klick) die Sprache der Seite. Sie startet in der Sprache des Spiels, und die Wahl wird gemerkt.

Nach einem gelungenen Update bietet die Seite einmal an, das Repository im Browser zu öffnen, damit du ihm einen Stern geben kannst. Nichts wird in deinem Namen markiert: Sie öffnet nur die Seite.

Die Dateien werden geprüft, bevor etwas ersetzt wird, und schlägt etwas fehl, bleiben die alten Dateien, wie sie waren.

Um das alles abzuschalten, öffne die Mods-Seite über das Pausenmenü und schalte unter Updates „Beim Start prüfen“ aus. Das wirkt ab dem nächsten Spielstart, und dann wird gar keine Anfrage gestellt: Die Prüfung wird übersprungen, bevor eine Verbindung geöffnet wird. Der Schalter ist `updates=0` im Abschnitt `[Vice Patch]` von `hexabyss-update.ini`, bei den übrigen Einstellungen des Mods. Deine Wahl (die Sprache, das „Später“ jedes Mods, ob der Stern angeboten wurde) steht in `hexabyss-update.ini` im selben Ordner.

Die einzige Anfrage geht an GitHub, GitHub sieht also deine IP-Adresse und einen allgemeinen Clientnamen. Sonst wird nichts gesendet.

## Wie es funktioniert

1. Das neueste Release im Repository des Mods hat `update.json` (das Manifest) und `update.json.sig`. Das Manifest enthält den Namen des Mods, die Version, das Release-Tag, optional die Versionshinweise und für jede Datei den Namen, den Release-Anhang, aus dem sie stammt, ihren SHA-256 und ihre Größe. Die Hinweise sind ein Text oder ein Text je Sprache (bis zu 16 Sprachen, so lang, wie die 128 KiB des Manifests erlauben); die Seite zeigt den in der Sprache des Spielers, sonst dieselbe Sprache einer anderen Region, sonst Englisch. Eine Zeile kann mit einer Markierung beginnen, die sie einem Abschnitt zuordnet: `[new]` (Neu), `[better]` (Verbesserungen), `[fix]` (Fehlerbehebungen) oder `[thanks]` (Danksagungen). Die Seite schreibt die Abschnittstitel selbst in der Sprache des Spielers, zeigt nur Abschnitte mit Zeilen und scrollt, wenn die Hinweise lang sind (Pfeiltasten, Steuerkreuz oder Stick oder Mausrad). Eine Zeile ohne Markierung wird als einfacher Text über den Abschnitten gezeigt.
2. Die DLL lädt beide, prüft die Signatur mit dem eingebauten öffentlichen Schlüssel und ignoriert das Release, wenn es nicht signiert ist, nicht zu diesem Mod gehört oder nicht neuer als die installierte Version ist.
3. Bei Zustimmung wird jede Datei heruntergeladen und ihre Größe und ihr SHA-256 werden mit dem Manifest verglichen.
4. Eine geladene DLL lässt sich unter Windows nicht überschreiben oder löschen, wohl aber umbenennen. Aus `VicePatch.dll` wird also `VicePatch.dll.old`, die neue Datei bekommt den Namen, und die `.old` wird beim nächsten Spielstart gelöscht. Schlägt ein Schritt fehl, werden die erledigten rückgängig gemacht.

### Sicherheit

- Die Signatur ist ECDSA P-256 über den SHA-256 des Manifests, geprüft mit der Kryptografie von Windows. Das GitHub-Konto zu übernehmen reicht nicht, um ein Update auszuliefern: Der private Schlüssel liegt auf dem Rechner des Betreuers, nicht auf GitHub.
- Nur HTTPS, nur `github.com/<the mod's repository>/releases/`, nur Dateinamen aus Buchstaben, Ziffern und `. _ -`, ohne Ordner.
- Eine Version, die nicht höher als die installierte ist, wird ignoriert, ein altes signiertes Manifest kann also niemanden zurücksetzen.
- Wurde die DLL umbenannt, bleiben Updates aus, weil das Update eine zweite Kopie neben der umbenannten hinterlassen würde.

### Mehrere Mods

Mods mit diesem Modul finden sich im Spiel über einen benannten Speicherblock (nach dem Prozess benannt). Der zuerst startende ist der Anführer: Er prüft alle registrierten Mods und zeigt eine Seite mit allen Updates. Die anderen registrieren sich nur. Jedes Update wird mit dem Schlüssel des Mods geprüft, zu dem es gehört. Der eigene Schalter eines Mods (`updates=0` in seinem Abschnitt von `hexabyss-update.ini`) verhindert, dass dieser Mod geprüft wird. Der Anführer prüft für alle, ist also sein eigener Schalter aus, wird in diesem Spiel nichts geprüft.

## Ein Release veröffentlichen (Betreuer)

Einmalig: `powershell -File scripts\sign-update.ps1 -NewKey`. Das speichert den privaten Schlüssel in `%USERPROFILE%\update-key.json` (oder in die Datei, die `UPDATE_KEY_FILE` nennt, wenn gesetzt) und gibt den öffentlichen Schlüssel für `src/features/update/config.h` aus. Sichere den privaten Schlüssel und halte ihn aus jedem Repository heraus. Geht er verloren, können installierte Kopien nie wieder aktualisiert werden, weil sie nur dem alten öffentlichen Schlüssel vertrauen.

Für jedes Release:

1. Setze `kVersion` in `src/features/update/config.h` und führe `build.bat` aus.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, mit `-Notes` für die Versionshinweise: ein Text oder `@{ en = '...'; 'pt-BR' = '...' }` für einen je Sprache. Eine Tabelle von Texten funktioniert nur, wenn das Skript aus einer PowerShell-Eingabe läuft (`.\scripts\sign-update.ps1 ...`), nicht über `powershell -File`, das sie in eine Zeichenkette verwandelt.
3. Erstelle `VicePatch.zip` wie bisher.
4. Lege das Release mit dem Tag `v<version>` an und lade `VicePatch.zip`, `update.json`, `update.json.sig` und `VicePatch.dll.upd` hoch.

Das Release darf nicht als Vorabversion markiert sein: „latest“ von GitHub überspringt diese, und die DLL liest `releases/latest`.

## Das Modul in einen anderen Mod einbauen

Kopiere `src/shared/update/`, rufe `update::start` mit Name, Repository, Version, Ordner, Dateiliste und öffentlichem Schlüssel des Mods auf (aus dem `start`-Hook des Mods, sobald das Spiel gestartet ist) und steuere die Seite aus der Schleife des Mods (siehe `src/features/update/update_feature.cpp`). Das Modul zeichnet nichts. Nur die Seite des Anführers wird gezeigt, die anderen Mods brauchen also keinen eigenen Bildschirm.

## Prüfungen

`test.bat` baut und startet `tests\update_test.cpp`: Versionen, den JSON-Leser, Hashes und Signaturen, den Dateitausch samt geladener DLL, das Rückgängigmachen bei Fehlern, die Wahl des Anführers, die Auswahl der Versionshinweise nach Sprache.

Um die Bildschirme ohne Release im Spiel auszuprobieren, baue mit `set CL=-DVP_UPDATE_FAKE` vor `build.bat`. Dieser Build tut so, als hätten zwei Mods ein Update, und die Installation dauert fünf Sekunden, mit einem Erfolg und einem Fehlschlag. Lösche `hexabyss-update.ini`, um die Seite nach Später oder nach dem Stern-Angebot erneut zu sehen.
