# update

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · **Deutsch** · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Bietet eine neuere Version auf einer Vollbildseite an, installiert sie und zeigt, wie es gelaufen ist. Prüfen, Herunterladen und Ersetzen der Dateien liegen in `src/shared/update/`; wie alles funktioniert, steht in [docs/UPDATING.md](../../../../docs/translations/de-DE/UPDATING.md).

## Wann sie erscheint

Der Spielstart hat zwei Blöcke (`Feature::first`, ausgeführt von `main.cpp`). Der erste beginnt, wenn das Spiel gestartet ist (`shared/gamestart.cpp`: die HUD-Komponente des Startbildschirms ist sichtbar), und enthält den Updater (und den pad cursor, der nur den Zeiger verbirgt): Er sucht nach einer Version und zeigt, falls es eine gibt, die Seite über dem Titelbildschirm. Der zweite Block, also jede andere Funktion (skip-start, Spiel beenden), beginnt erst, wenn der erste fertig ist: kein Update, der Spieler wählte Später oder Weiterspielen, oder das Update ist abgeschlossen. Schließt der Spieler das Spiel, läuft nichts weiter.

Die Reihenfolge zählt, weil das Spiel zweimal lädt. Die Seite erscheint über dem ersten Laden. Das zweite, nachdem der Titelbildschirm übersprungen ist, verdeckt jedes unserer Fenster, das noch offen ist, egal welches. Nichts darf also den Titelbildschirm überspringen, solange die Seite offen ist, und die Seite ist weg, bevor skip-start seine Taste drückt.

Hat der Spieler die Prüfung ausgeschaltet (`updates=0` im Abschnitt des Mods in `hexabyss-update.ini`, `[Vice Patch]` bei den Filtern, den die Mods-Seite schreibt), sagt `update::checksOff` das vor allem anderen: `prefetch` stellt keine Anfrage und `start` beginnt keine Prüfung, der erste Block endet also sofort.

Die Prüfung selbst beginnt früher: Beim Laden der DLL holt `update::prefetch` im Hintergrund das Manifest des Mods. Das Spiel braucht mehrere Sekunden zum Laden, die Antwort ist also bereit, wenn der erste Block beginnt, und der Block wartet nur seine eine Sekunde Pause ab (die anderen Mods mit dem Modul registrieren sich in dieser Zeit). Bekam der frühe Abruf keine gültige Antwort (noch kein Netz), ruft die Prüfung erneut ab.

Der zweite Block wartet höchstens 15 Sekunden auf eine Prüfung ohne Antwort (kein Netz, langsames GitHub): Die Seite wird für diese Sitzung übersprungen und das Spiel läuft weiter.

## Die Seite

Ein Sonnenuntergang mit Palmensilhouetten, im Code aus zwei Masken gezeichnet (`src/shared/palms_data.cpp`), aufgebaut wie der Speicherbildschirm des Spiels: oben links der Titel, links die Mods, rechts Einzelheiten und Versionshinweise des gewählten Mods, unten rechts die Aufforderungen. Es ist ein transparentes Fenster über dem ganzen Spielfenster, das nie den Fokus nimmt und die Eingaben des Spiels verborgen hält, solange es offen ist.

Der Himmel braucht einige hundert Millisekunden zum Zeichnen, er wird also einmal pro Fenstergröße gezeichnet und danach kopiert. Gerät irgendein Fenster über die Seite, holt sie sich wieder nach oben und protokolliert das.

Schritte:

1. **Fragen:** eine Zeile pro Mod mit installierter und neuer Version. Bestätigen aktualisiert; Zurück bedeutet später (einen Tag lang keine neue Frage).
2. **Aktualisieren:** Während ein Mod installiert wird, zeigt seine Zeile den angekommenen Anteil und unten einen Balken; ein wartender Mod hat einen leeren Ring; ein fertiger Mod hat ein blaugrünes Häkchen und ein fehlgeschlagener ein orangefarbenes Ausrufezeichen. Die Einzelheiten rechts sagen dasselbe in Worten. Die Auswahl kann jederzeit zwischen den Mods wechseln. Zurück blendet die Seite aus und das Update läuft weiter.
3. **Ergebnis:** „starte das Spiel neu, um abzuschließen“, oder dass nichts geändert wurde. Spiel schließen beendet das Spiel (der Prozess wird beendet, sobald das Spielfenster weg ist, spätestens nach 10 Sekunden), Weiterspielen blendet die Seite aus. Nach einem gelungenen Update bietet eine dritte Aufforderung an, das Repository im Browser zu öffnen, um ihm einen Stern zu geben. Das wird einmal pro Mod angeboten: `star=1` im Abschnitt des Mods in `hexabyss-update.ini` verhindert, dass es wiederkommt.

## Sprache

Die Seite startet in der Spielsprache (die Einstellung des Launchers, sonst die von Windows, sonst die des Pausenmenüs), und der Spieler kann sie mit einer Reiterleiste unten links ändern, im Stil der Reiterleisten des Spiels: Pfeile links und rechts, LB und RB (L1 und R1 auf PlayStation) oder ein Klick auf einen Reiter oder die Tasten an den Enden. Sie hat die 13 Sprachen, die der Launcher anbietet. Die Wahl wird als `language=` in `hexabyss-update.ini` gespeichert und gilt für die eigenen Bildschirme der Mods; die Zeile Spiel beenden folgt weiter der Spielsprache.

Die Texte der Seite stehen in `strings.cpp` (die Übersetzungen stammen von diesem Projekt). Die Versionshinweise kommen aus dem Manifest, ein Text je Sprache, wenn der Betreuer sie liefert. Jede Zeile kann mit `[new]`, `[better]`, `[fix]` oder `[thanks]` beginnen; die Seite gruppiert die Zeilen unter diesen Titeln (die Titel stehen in `strings.cpp`), in dieser Reihenfolge, und überspringt leere Gruppen. Siehe docs/UPDATING.md.

`config.h` enthält den Namen, das Repository, die Version und den öffentlichen Schlüssel. Heißt die DLL nicht `VicePatch.dll`, bleiben Updates ausgeschaltet.
