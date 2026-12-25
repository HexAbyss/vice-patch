# Rozwijanie

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · **Polski** · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## Układ

```
src
├── main.cpp          wejście DLL i pętla; nie zna żadnej funkcji
├── features.cpp      lista funkcji, po jednej linijce
├── features.h
├── shared            kod używany przez więcej niż jedną funkcję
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
│   └── update        aktualizator: sprawdzanie, pobieranie, podmiana plików (bez rysowania)
└── features          jeden folder na poprawkę, każdy z własnym README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 testy uruchamiane przez test.bat
scripts               sign-update.ps1, który podpisuje wydanie
```

`main.cpp` uruchamia wątek, który raz wywołuje `init` każdej funkcji, a potem w pętli jej `tick`. `Feature` to nazwa, `init`, `tick` i opcjonalnie `start`, `busy` oraz znacznik `first` (zobacz `src/shared/feature.h`). Start gry ma dwa bloki: funkcje oznaczone `first` zaczynają się, gdy gra wystartowała (`gamestart.cpp`), a pozostałe dopiero, gdy żadna z nich nie jest już `busy`. Dziś pierwszy blok to aktualizator i pad cursor (wskaźnik musi pozostać ukryty nad stroną aktualizatora). Wejście gry jest znajdowane i ukrywane przed nią, gdy tylko wystartuje, aby strony z pierwszego bloku mogły nie dopuścić do reakcji gry.

Aby dodać poprawkę, utwórz `src/features/<name>/`, napisz `Feature` i dodaj ją do `src/features.cpp`. `build.bat` kompiluje każdy folder osobno, więc nazwy plików mogą się powtarzać między funkcjami. Jedynym wyjątkiem od zasady „każdy folder osobno” jest `src/shared/update/`, który `build.bat` wymienia w osobnej linijce.

## Kod wspólny

| Plik | Co daje |
|---|---|
| `game.cpp` | stan gry odczytany z pamięci |
| `window.cpp` | znalezienie okna gry i sprawdzenie, czy jest na wierzchu |
| `devices.cpp` | urządzenie ostatniego prawdziwego sygnału, ustalane przez sam mod: klawiatura i mysz przez hooki niskiego poziomu, pady przez XInput i Windows.Gaming.Input (PlayStation odróżniany od Xbox po producencie) |
| `input.cpp` | ostatnie urządzenie wejściowe (klawiatura lub mysz kontra pad, i który pad) dla podpowiedzi i wskaźnika, na podstawie `devices.cpp` |
| `pad.cpp` | przyciski pada z SDL3 i XInput, dla klawiszy, na które reagują nasze ekrany |
| `inputblock.cpp` | ukrywanie wejścia przed grą na każdej drodze (tabela launchera, SDL, XInput, komunikaty i odpytywanie klawiatury) oraz dodawanie przycisków pada do tego, co gra czyta |
| `pausehook.cpp` | dodawanie wierszy do listy pauzy gry w trakcie jej budowania, odróżnianie ich od wierszy innych modów i wykrywanie zatwierdzenia na nich (metoda jest w [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | prośba o dwa wiersze pauzy do rozszerzacza skryptów, gdy załadowany jest taki z własnymi wierszami |
| `texthook.cpp` | własne teksty dla etykiet gry |
| `pausemenu.cpp` | który wiersz pauzy jest zaznaczony i (dla rozwiązania zapasowego) rysowanie wiersza jako niezaznaczonego kodem samej gry |
| `gamelang.cpp` | język ustawiony w grze, czytany z tekstu menu pauzy |
| `lastinput.cpp` | bajt mówiący, jakiego rodzaju urządzenia użyto ostatnio: jest tylko zapisywany, aby podpowiedzi gry podążały za urządzeniem znalezionym przez `devices.cpp` |
| `gamestart.cpp` | kiedy gra wystartowała (widać komponent HUD z otwarcia, odczytany z pamięci gry), co rozpoczyna bloki startu, oraz czy ekran otwarcia jest widoczny |
| `settings.cpp` | to, co wybrał gracz, w `hexabyss-update.ini` w folderze mods: język, propozycja gwiazdki i liczby poszczególnych modów |
| `inifile.cpp` | układa sekcję tego pliku z tytułem i opisem nad każdą grupą ustawień oraz objaśnieniem po każdej wartości, aby można ją było edytować ręcznie (`setValue` zachowuje to objaśnienie przy zmianie wartości); `src/settings_layout.cpp` wymienia grupy sekcji Vice Patch (funkcja, która trzyma tam nowe ustawienie, dodaje swoją grupę), a `main.cpp` uruchamia to raz na starcie |
| `ui.cpp` | czcionka nagłówków gry, podpowiedzi dolnego paska oraz klawisze i przyciski, które na nie odpowiadają |
| `question.cpp` | panel pytania w stylu gry z odpowiedziami, używany przez Wyjdź z gry i aktualizator |
| `layered.h` | umieszczanie przezroczystego okna nad układem 1080p gry i rysowanie w nim |
| `palms.cpp`, `palms_data.cpp` | sylwetki palm na stronach pełnoekranowych, z dwóch masek |
| `update/` | znajdowanie nowszego wydania, weryfikacja i podmiana plików oraz sposób, w jaki mody w jednym procesie dzielą sprawdzanie (zobacz [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | hooki (także na funkcję już przechwyconą przez inny mod, przy kilku modach instalujących naraz) i log |

## Budowanie i próba

`build.bat` tworzy `build\dist\VicePatch.dll`. Zamknij grę, skopiuj DLL do jej folderu `mods`, uruchom grę. Log to `VicePatch.log` obok DLL, a z poprzedniego uruchomienia `VicePatch.previous.log`.

`test.bat` buduje i uruchamia testy, które nie wymagają gry.

## Pułapki

- `windows.h` definiuje `near` i `small`; nie używaj ich jako nazw.
- Zdefiniuj `NOMINMAX` i używaj `std::min` oraz `std::max` z GDI+.
- `__try` działa tylko w małych funkcjach bez obiektów C++ wymagających zwijania stosu.
- Układ pamięci gry pochodzi z jednej wersji. Jeśli tabela nie zostanie znaleziona, funkcja zapisuje to w logu i nic nie robi.
- Inne mody przechwytują te same funkcje, często w tej samej chwili. Używaj `hook::installOrChain`, który raz czyta pierwsze bajty i zapisuje tylko, gdy się nie zmieniły, i nie licz na kolejność działania hooków.
- Wiersze dodane do listy pauzy znajduje się po etykiecie, nigdy po miejscu na liście: inne mody też dodają wiersze, przed i po.
