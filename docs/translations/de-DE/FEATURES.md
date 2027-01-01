# Funktionen

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · **Deutsch** · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Alles, was Vice Patch macht, ein Abschnitt je Funktion. Jede Funktion hat außerdem eine README in ihrem Ordner unter `src/features/` mit den Einzelheiten zur Arbeitsweise.

| Funktion | Was sie tut |
|---|---|
| [Spiel beenden](#spiel-beenden) | eine Zeile „Spiel beenden“ am Ende des Pausenmenüs |
| [Mods-Seite](#mods-seite) | eine Zeile „Mods“ über dem Beenden und eine Seite mit den Einstellungen jedes Mods |
| [Bildschirmfilter](#bildschirmfilter) | nimmt Vignette, Farbstich, Filmkorn, Linseneffekte und Hitzeflimmern des Spiels weg |
| [Start überspringen](#start-überspringen) | geht selbst am dunklen Titelbildschirm vorbei |
| [Zeiger mit Controller](#zeiger-mit-controller) | blendet den Mauszeiger aus, während ein Controller benutzt wird |
| [Vibration](#vibration) | der Controller antwortet auf das, was du in den Bildschirmen von Vice Patch tust |

Der Mod liest die im Spiel eingestellte Sprache, die Zeile Spiel beenden und ihr Beenden-Bildschirm folgen ihr also. Lässt sich diese Einstellung nicht lesen, wird die Sprache an den Wörtern des Pausenmenüs erkannt.

## Spiel beenden

Das Pausenmenü bietet keine Möglichkeit, das Spiel zu verlassen. Diese Funktion fügt am Ende der Liste, nach Mods, eine Zeile hinzu.

- Wähle sie, indem du von Mods nach unten oder von Karte nach oben gehst, mit Steuerkreuz, Stick oder Pfeiltasten. Ein Klick geht auch.
- Die Hervorhebung des Spiels verlässt die Zeile, auf der sie war, nur eine Zeile wirkt also ausgewählt.
- Bestätigen öffnet den bildschirmfüllenden Hinweis des Spiels mit "Speichern und beenden", "Abbrechen" und "Ohne Speichern beenden". Die letzte Option muss gehalten werden, ein kurzer Druck tut also nichts. Abbrechen geht zurück ins Pausenmenü, und Beenden schließt das Spielfenster wie seine Schließen-Schaltfläche.
- "Speichern und beenden" schließt das Spiel erst, wenn der neue Spielstand auf der Festplatte geprüft ist; wird kein Speicherordner gefunden, sobald das Spiel fertig gespeichert hat. Wird das Speichern nicht bestätigt, bleibt das Spiel geöffnet und der Bildschirm bietet an, es erneut zu versuchen, abzubrechen oder ohne Speichern zu beenden.
- Lässt sich der Bildschirm des Spiels nicht nutzen, zeichnet Vice Patch stattdessen eine eigene Ja-Nein-Frage. Ihre Aufforderungen zeigen Xbox-Buchstaben, PlayStation-Symbole oder Tasten, je nachdem, was du zuletzt benutzt hast, und solange sie offen ist, bekommt das Spiel keine Eingaben.

Einzelheiten: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.de-DE.md).

## Start überspringen

Das Spiel öffnet mit einem dunklen Bildschirm und wartet auf eine Taste. Der Patch weiß aus dem Speicher des Spiels, dass dieser Startbildschirm läuft, und drückt die Taste für dich, zuerst mit dem Controller und ersatzweise mit einer Taste: Umschalt oder, bei nativen Launchern mit TrueKeys, die Eingabetaste. Danach zeigt das Spiel die Tastenhinweise deines Geräts (PlayStation- oder Xbox-Controller).

Einzelheiten: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.de-DE.md).

## Zeiger mit Controller

Der Mauszeiger bleibt auf dem Bildschirm, während du mit einem Controller spielst. Er wird bei der ersten Controller-Eingabe ausgeblendet und kommt bei der ersten Tastatur- oder Mauseingabe zurück. Auf dem Titelbildschirm bleibt er mit jedem Gerät verborgen.

Einzelheiten: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.de-DE.md).

## Mods-Seite

Eine Zeile „Mods“ steht über „Spiel beenden“ am Ende des Pausenmenüs. Bestätigen (oder Klicken) öffnet den Einstellungsbildschirm des Spiels mit einem einzigen Reiter, Vice Patch: die Bildschirmfilter und darunter „Beim Start prüfen“ (Updates).

- Das Spiel zeichnet und steuert diesen Bildschirm wie die übrigen Einstellungen, mit der Notiz zur gewählten Zeile und den Tastenhinweisen. Die Texte sind in der Sprache des Spiels.
- Die Taste des Spiels für den Standard setzt die gewählte Zeile zurück, die für alles setzt jede Zeile zurück: die Filter auf 10 (den des Spiels) und die Update-Prüfung auf an. Die Einstellungen des Spiels bleiben unberührt.
- Die Auswahl wird sofort in `hexabyss-update.ini` gespeichert, die jede Einstellung in Kommentaren erklärt, falls du sie lieber von Hand bearbeitest.
- Wenn der Bildschirm des Spiels nicht genutzt werden kann (zum Beispiel nach einem Update des Spiels), zeichnet Vice Patch eine eigene Seite im selben Stil mit denselben Einstellungen. Dort wechseln die Schultertasten oder Q und E den Mod, die Taste X setzt die Zeile auf den Standard, und Zurück schließt die Seite.

Einzelheiten: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.de-DE.md).

## Bildschirmfilter

Das Spiel legt eine dunkle Vignette auf die Ränder und den oberen Teil des Bildschirms, einen warmen gelbgrünen Farbstich über das Bild und in manchen Effekten Filmkorn, Linsensäume und Verzerrung sowie Hitzeflimmern über heißem Boden. Jeder hat einen Schieberegler im Reiter von Vice Patch auf der Mods-Seite: 0 entfernt ihn, 10 behält den des Spiels (Standard). Die Wahl wird gemerkt.

Einzelheiten: [src/features/filters/README.md](../../../src/features/filters/docs/README.de-DE.md).

## Vibration

Wenn du mit einem Controller spielst, antworten die eigenen Bildschirme von Vice Patch mit einem kurzen Impuls der Motoren.

- Mods-Seite, wenn der Mod sie selbst zeichnet: ein Impuls beim Öffnen, bei jedem Wechsel der Zeile, bei jeder Änderung eines Werts und beim Zurückgehen. L1 (LB) spürt man links am Controller, R1 (RB) rechts.
- Spiel beenden: ein Impuls, wenn der Beenden-Bildschirm erscheint und bei jeder Wahl, und ein weiterer, wenn das Speichern nicht bestätigt wird.
- Update-Seite: ein doppelter Impuls, wenn sie erscheint, ein Impuls bei jeder Auswahl und einer am Ende, der sagt, ob das Update geklappt hat.
- Tastatur und Maus lassen den Controller nie vibrieren, und es gibt keine Einstellung, um die Vibration abzuschalten.
- Gedacht ist sie für Xbox-Controller, DualSense, DualSense Edge und DualShock 4, über USB oder Bluetooth. Bisher wurde sie an einem DualSense über USB ausprobiert.

Einzelheiten: [DEVELOPING.md](DEVELOPING.md).
