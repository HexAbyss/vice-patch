# exit-game

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · **Polski** · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Dodaje do menu pauzy dwa wiersze, „Mods” i „Wyjdź z gry” (w tej kolejności), a przed zamknięciem pytanie w stylu pytań o zapis i wczytanie z samej gry (ciemny panel u dołu ekranu z nagłówkiem, różową kreską, wierszem tekstu i podpowiedziami tak i nie). Wszystko jest w języku gry.

- Oba wiersze są wierszami własnej listy pauzy gry: gra buduje je swoim kodem, więc poruszają się, podświetlają i wsuwają jak pozostałe, z padem, klawiaturą i myszą. Trafiają na koniec listy, za wierszami, które inne mody stawiają obok Ustawień. Zatwierdzenie lub kliknięcie na Wyjdź z gry otwiera pytanie; na Mods otwiera stronę Mods (`features/mods-menu`), która ma ekran i sterowanie, dopóki nie zostanie zamknięta.
- Każdy wiersz jest kopią wiersza Ustawień, tworzoną, gdy gra czyta opis listy (`shared/pausehook.cpp`). Kopia dostaje nazwę, której nie ma żaden inny wiersz listy, bo gra znajduje fokus wiersza po nazwie, oraz własną etykietę, czyli hash, którego gra szuka w swoich tabelach tekstów; hook na to wyszukiwanie odpowiada na te hashe tekstem w języku gry (`shared/texthook.cpp`), a ikony wyjścia i gry są ikonami samej gry. Wiersze odróżnia się od innych po tej etykiecie, nie po miejscu na liście, więc pozostają poprawne, gdy inne mody dodają własne wiersze w dowolnym miejscu. Hook na rozdzielaczu poleceń gry zauważa zatwierdzenie na jednym z tych wierszy i nie przepuszcza go do gry. [PAUSE-MENU-ROWS.md](../../../../docs/translations/pl-PL/PAUSE-MENU-ROWS.md) wyjaśnia tę metodę innym modom.
- Jeśli wersja gry nie jest tą, z której wzięto adresy, albo hook się nie powiedzie, w grze nic się nie zmienia, a oba wiersze są rysowane nad nią przez przezroczyste okno (`overlay.cpp`), jak wcześniej: wiersz samej gry jest wtedy rysowany jako niezaznaczony, gdy zaznaczony jest nasz (`shared/pausemenu.cpp`). Log mówi, który z dwóch sposobów działa (`exit-game: the pause rows are ...`).
- Tak: krzyżyk na padzie / A na Xboksie, Enter lub kliknięcie podpowiedzi. Wysyła `WM_CLOSE` do okna gry, a jeśli proces nadal żyje po 10 sekundach, kończy go.
- Nie: kółko na padzie / B na Xboksie, Esc lub Backspace albo kliknięcie podpowiedzi.
- Podpowiedzi pokazują klawisze, symbole PlayStation albo litery Xbox, zależnie od ostatnio użytego urządzenia (`shared/devices.cpp`). Gdy używany jest pad, wskaźnik nie jest pokazywany nad pytaniem.
- Język pochodzi z `shared/gamelang.cpp`, który czyta tekst menu pauzy gry raz przy każdym otwarciu menu. Jeśli nic nie znajdzie, używa języka systemu.
- To, który wiersz jest zaznaczony, jest czytane z pamięci gry (`pausemenu::selectedRow()`), więc jest poprawne niezależnie od tego, co przesunęło zaznaczenie, a etykieta wiersza mówi, czy to jeden z tych dwóch.
- Hooki dołączają się za tymi, które inne mody już założyły na te same funkcje, i nie psują się, gdy kilka modów zakłada swoje w tej samej chwili (`shared/hook.cpp`).

Dopóki pytanie jest na ekranie, gra nie dostaje sygnałów z pada ani klawiatury (`shared/inputblock.cpp`), więc odpowiedź nie wciska jednocześnie wstecz ani zatwierdź w menu pauzy. Przycisk trzymany podczas odpowiedzi pozostaje ukryty, dopóki nie zostanie puszczony.

Jeśli pętla łatki zatrzyma się na ćwierć sekundy, ukryte sterowanie samo wraca do gry (`inputblock::heartbeat()`), a tick trwający ponad 100 ms trafia do logu.

Ograniczenia: jeśli w tym launcherze nie zostanie znaleziona tabela wejścia, log to powie, a gra też zobaczy odpowiedź. Ukrywanie działa na każdej drodze, którą przycisk dociera do gry: tabela padów launchera, SDL, XInput (w tym wirtualny pad Steam), tabela klawiatury, komunikaty okna i raw input oraz odpytywanie klawiszy, tak jak opisuje `shared/inputblock.cpp`.

Pliki: `exit_game.cpp` (zachowanie), `overlay.cpp` (rysowanie, dla rozwiązania zapasowego), `strings.cpp` (teksty; tłumaczenia są tego projektu, nie gry, poza portugalskimi i angielskimi nazwami pozycji sprawdzonymi w grze).
