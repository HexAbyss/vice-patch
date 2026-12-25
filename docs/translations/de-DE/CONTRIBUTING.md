# Mitmachen

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · **Deutsch** · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Danke für deine Hilfe. Vice Patch ist eine einzige DLL mit Fehlerbehebungen und kleinen Ergänzungen für das Spiel. Jede Behebung liegt in ihrem eigenen Ordner, ein Beitrag besteht also meist aus einem Ordner und einer Zeile in einer Liste.

## Etwas im Spiel stimmt nicht?

Du musst keinen Code schreiben. Wenn sich das Spiel falsch verhält und der Patch das beheben könnte, [eröffne ein Issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) mit dem Formular „Fix or feature suggestion“. Sag, wo im Spiel es passiert, was du siehst und was du erwartet hast. Ein Video oder Screenshot hilft, ebenso `VicePatch.log`, wenn der Patch beteiligt ist.

## Du hast eine Behebung?

Schick einen Pull Request. Eine neue Behebung ist ein Ordner unter `src/features/<name>/` mit einer `README.md` und eine Zeile in `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) zeigt den Aufbau des Codes, und die Schritte unten decken den Rest ab. Bist du unsicher, ob die Idee passt, eröffne zuerst ein Issue und frag.

## Wohin eine Änderung gehört

- **Eine Behebung oder kleine Ergänzung für das Spiel:** hierher, als Funktionsordner unter `src/features/`.
- **Übersetzungen der Zeile zum Beenden:** hierher, in `src/features/exit-game/strings.cpp`. Nur Portugiesisch (Brasilien) und Englisch sind am Text des Spiels geprüft, die Korrektur eines Muttersprachlers mit dem Spiel in dieser Sprache ist also willkommen.

## Bevor du anfängst

1. Sieh dir die [offenen Issues](https://github.com/HexAbyss/vice-patch/issues) an. Ist deine Idee nicht dabei, eröffne eines und sag, was du vorhast.
2. Arbeite auf einem Branch namens `feat/...` oder `fix/...`. Committe nicht auf `main`.
3. Halte den Pull Request klein und bei einer Sache.

## Was jede Änderung einhalten muss

- Nur offline. Nichts hier darf das Online-Spiel berühren.
- Eine DLL, kein Installer, keine zusätzlichen Dateien für den Nutzer. Die Installation bleibt „eine Datei nach `mods` kopieren“.
- Keine Spieldateien, Schlüssel oder extrahierten Assets im Repository. Screenshots des Patches in Aktion sind in Ordnung.
- Eine Funktion hat ihren eigenen Ordner mit einer `README.md`. Code, den eine zweite Funktion braucht, wandert nach `src/shared/`; bis dahin bleibt er in der Funktion.
- Schreib Code, Dokumentation und Commit-Nachrichten auf Englisch.

## Bauen

Du brauchst Visual Studio oder die Build Tools mit „Desktop development with C++“. Im Ordner des Repositorys:

```
build.bat
```

Das erzeugt `build\dist\VicePatch.dll`. Kopiere sie bei geschlossenem Spiel in den Ordner `mods` und probiere deine Änderung im Spiel aus. [docs/DEVELOPING.md](DEVELOPING.md) erklärt den Aufbau des Codes.

## Den Pull Request eröffnen

- Sag, was sich geändert hat und warum, und wie du es ausprobiert hast. Hast du es nicht im Spiel laufen lassen, sag das.
- Verknüpfe das Issue, das er schließt, mit `Closes #N`.
- Fülle die Pull-Request-Vorlage aus.

Ein Betreuer prüft und merged. Bitte merge deinen eigenen Pull Request nicht.

## Testen

Ein guter Testbericht ist so nützlich wie ein Patch. Nenne Spielversion und Launcher-Version, was du getan und gesehen hast, und häng `VicePatch.log` an (und `VicePatch.previous.log`, wenn es um den Lauf davor geht).

Mit deinem Beitrag stimmst du zu, dass deine Arbeit unter der [MIT-Lizenz](../../../LICENSE) veröffentlicht wird und dass du den [Verhaltenskodex](CODE_OF_CONDUCT.md) einhältst.
