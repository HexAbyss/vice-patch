# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · **Deutsch** · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Das Spiel öffnet mit einem dunklen Bildschirm mit zwei Aufforderungen unten (Kontoauswahl und „Player“) und tut nichts, bis der Spieler eine Taste drückt. Diese Funktion drückt die Taste für den Spieler.

Diese Funktion beginnt, nachdem die Seite des Updaters geschlossen ist. Mit `shared/gamestart.cpp` prüft sie das HUD des Titelbildschirms, den Fensterfokus und den Pausenzustand. Das Spiel ignoriert Eingaben in den ersten Sekunden, daher versucht sie es jede halbe Sekunde, solange der Titelbildschirm zu sehen ist, höchstens 120-mal. Der Mauszeiger bleibt auf diesem Bildschirm verborgen.

Wenn die Eingabetabelle des Launchers vorhanden und ein Controller angeschlossen ist, fügt `inputblock::press` dem, was vom Controller gelesen wird, ein A hinzu, damit das Spiel im Controller-Modus startet. Andernfalls drückt die Funktion mit `SendInput` die Umschalttaste. Bei nativen Launchern mit geladenem TrueKeys drückt sie stattdessen die Eingabetaste. Die Standardbelegung der TrueKeys-Menüs legt die Eingabetaste und den Linksklick auf die Leertaste, womit das Profil angenommen wird. Eine eigene Belegung der Eingabetaste kann das ändern.

Der Tastaturweg prüft vor dem Senden einer Taste, dass das Spielfenster noch im Vordergrund ist. Die Eingabetaste wartet, bis Eingabe, Alt, Strg, Umschalt und die Windows-Tasten losgelassen sind, damit kein Tastenkürzel ausgelöst wird.

Ein Launcher, der aus dem Spiel ein eigenes Windows-Programm baut, kann diesen Bildschirm selbst überspringen, bevor ein Spieler einen Controller hat, und das Spiel meldet dann womöglich, der Controller sei getrennt. Die DLL schaltet das beim Laden ab (`src/main.cpp`), sodass nur diese Funktion den Bildschirm überspringt. Das schnellere erste Laden dieses Launchers wird dabei mit abgeschaltet.

Die Tastenhinweise des Spiels folgen dem Gerät, das `shared/devices.cpp` findet: `shared/input.cpp` schreibt es als Tastatur, Xbox oder PlayStation in das Byte, in dem der Launcher die letzte Eingabeart hält (`shared/lastinput.cpp`, zur Laufzeit über sein Codemuster gefunden). Wird das Byte nicht gefunden, sagt das Protokoll es.
