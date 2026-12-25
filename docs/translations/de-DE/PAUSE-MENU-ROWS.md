# Eine Zeile zum Pausenmenü hinzufügen

[English](../../PAUSE-MENU-ROWS.md) · [Português (Brasil)](../pt-BR/PAUSE-MENU-ROWS.md) · [Português (Portugal)](../pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](../es-MX/PAUSE-MENU-ROWS.md) · [Français](../fr-FR/PAUSE-MENU-ROWS.md) · **Deutsch** · [Italiano](../it-IT/PAUSE-MENU-ROWS.md) · [Polski](../pl-PL/PAUSE-MENU-ROWS.md) · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

Jeder Mod kann der Pausenliste des Spiels eine Zeile hinzufügen, und jeder wird ohne Kenntnis der anderen geschrieben. Das Spiel koordiniert sie nicht, Zeilen, die allein funktionieren, können also zusammen kaputtgehen: Eine Beschriftung landet auf der falschen Zeile, zwei Zeilen leuchten gleichzeitig, ein Klick öffnet den Bildschirm eines anderen Mods. Vice Patch fügt seine Zeilen (Mods und Spiel beenden) so hinzu, wie diese Seite es beschreibt, und sie bleiben richtig, wenn andere Mods davor oder danach Zeilen einfügen. Folgen alle Mods denselben Regeln, bleiben Mods verträglich, die nie voneinander gehört haben.

Die Adressen und Offsets dieser Spielversion stehen in [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), das zugleich das funktionierende Beispiel ist.

## Wie das Spiel die Liste baut

Jedes Mal, wenn sich das Pausenmenü öffnet, liest das Spiel eine Layoutbeschreibung: sechs Zeilen (Karte bis Einstellungen), jede mit eigenen Kindelementen, und zuletzt ein verborgenes Stapelfeld. Eine Parser-Funktion liest die Beschreibung, und kurz darauf werden die Widgets angehängt. Die Liste enthält für jede Zeile der Beschreibung ein Zeilen-Widget.

Eine Zeile wird hinzugefügt, indem man die Beschreibung der Einstellungen-Zeile mit der Kopierfunktion des Spiels kopiert und die Kopie in die Beschreibung einhängt, bevor der Parser sie liest. Das Spiel baut, platziert und animiert die Kopie dann wie seine eigenen Zeilen. Eine Kopie beginnt mit drei Dingen, die zu den Einstellungen gehören und geändert werden müssen: einem Namen, einer Beschriftung und einem Symbol.

## Regeln

1. Hänge die Kopie hinter die letzte Zeile, vor das Stapelfeld. Auf einen festen Platz wie „die siebte Zeile“ setzen auch alle anderen Mods ihre. Verlange aus demselben Grund nicht, dass die Beschreibung genau sieben Kindelemente hat: Zeilen anderer Mods können schon da sein.
2. Gib der Kopie einen Namen, den sonst niemand benutzt. Das Spiel findet Fokus und Befehle einer Zeile über ihren Namen, und Kopien einer Beschreibung beginnen mit demselben Namen. Bei zwei gleichen Namen leuchten beide Zeilen zusammen. Der Name ist Text in einem Puffer, der der Kopie gehört, überschreibe also seine letzten zwei Zeichen mit `~` und einem Buchstaben, den keine andere Zeile der Beschreibung benutzt. Lies zuerst deren Namen. Eine Ziffer wie `~1` ist die erste Wahl vieler Mods, meide also Ziffern.
3. Gib der Zeile eine eigene Beschriftung. Die Beschriftung ist ein Hash, den das Spiel in seinen Texttabellen nachschlägt. Wähle einen Hash außerhalb der Tabellen des Spiels und beantworte ihn im Hook der Textsuche (Vice Patch nutzt `0x56504D00` plus eine Platznummer). Diese Beschriftung ist auch die Identität der Zeile: Von da an ist die Zeile diejenige, die sie zeigt.
4. Finde deine Zeile an dem, was sie ist, nicht daran, wo sie steht. Die Liste entspricht nicht immer Zeile für Zeile der Beschreibung, weil andere Mods nach dem Anhängen Widgets direkt in die Liste setzen können. Eine frisch angehängte Kopie zeigt noch die Beschriftung der Einstellungen, und die Einstellungen-Zeile des Spiels steht davor. Die hinzugefügten Zeilen sind also die letzten, die noch die Beschriftung der Einstellungen zeigen. Ist sie beschriftet, erkenne die Zeile an ihrer eigenen Beschriftung.
5. Setze Beschriftung und Symbol, nachdem die ursprüngliche Anhängefunktion zurückgekehrt ist. Vor deinem installierte Hooks haben dann ihre Arbeit schon getan, und was sie auf deine Zeile setzen, bleibt nicht.
6. Nimm Bestätigen nur auf deiner Zeile an. Prüfe im Befehls-Hook an der Beschriftung, ob die ausgewählte Zeile deine ist, und reiche jeden anderen Befehl unverändert weiter. Lies die ausgewählte Zeile aus dem Speicher des Spiels (siehe `pausemenu::selectedRow()`), nicht aus der Position des Zeigers.
7. Lass Zeilen in Ruhe, die du nicht hinzugefügt hast. Keine Beschriftung, kein Symbol, kein Name und keine Aktion auf einer Zeile, die nicht deine ist.
8. Denk beim Hooken an andere Mods. Mods starten zusammen und hooken dieselben Funktionen. Beginnt die Funktion bereits mit einem Sprung, hänge dich daran an: Dein Hook ruft als Original auf, was dieser Sprung erreicht. Lies die ersten 8 Bytes einmal, baue das Trampolin aus dieser Kopie und schreibe den Sprung nur, wenn die Bytes noch dieselben sind (ein Compare-and-Swap); sonst beginne neu mit dem, was dort steht. `hook::installOrChain` tut das.
9. Schlägt eine Prüfung fehl, ändere nichts. Sind die Bytes nicht die erwarteten oder werden Liste oder Zeilen nicht gefunden, bleibt das Pausenmenü so, wie das Spiel es macht.

## Was weiter außer Reichweite bleibt

Ein Mod, der seine Zeile über einen festen Platz wählt oder einen Namen wiederverwendet, kann die Zeilen von Mods zerstören, die dasselbe tun. Diese Regeln halten deine eigene Zeile in solcher Gesellschaft richtig; die der anderen reparieren sie nicht.

## Eine Zeile prüfen

Starte das Spiel mit deinem Mod und einem oder mehreren Mods, die Zeilen hinzufügen. Die Reihenfolge, in der Mods ihre Hooks installieren, ändert sich von Lauf zu Lauf, starte es also einige Male. Prüfe dann mit Tastatur, Maus und Controller:

- jede Zeile zeigt ihren eigenen Text und ihr Symbol;
- immer nur ein Hervorhebungsbalken leuchtet, und die Pfeile gehen durch alle Zeilen;
- jede Zeile öffnet ihren eigenen Bildschirm, und die Einstellungen-Zeile öffnet die Einstellungen;
- das Protokoll deines Mods zeigt die installierten Hooks und keinen Fehler.
