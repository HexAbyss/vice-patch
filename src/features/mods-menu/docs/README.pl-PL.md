# mods-menu

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · **Polski** · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Strona Mods, otwierana z wiersza „Mods”, który `exit-game` rysuje nad „Wyjdź z gry”. Jest narysowana jak strona Ustawień samej gry (układ, kolory i kontrolki zmierzono na niej w 1080p): tytuł u góry po lewej, pod nim mody jako pochylone karty, ustawienia wybranego moda jako wiersze po lewej, uwaga o zaznaczonym wierszu po prawej, pozycja na liście („2 / 5”) u dołu po lewej i podpowiedzi u dołu po prawej.

- To jedno przezroczyste okno nad całym oknem gry, które nigdy nie przejmuje fokusu (`page.cpp`). Gdy jest otwarte, `inputblock::hold` nie dopuszcza do gry sygnałów z pada i klawiatury. Klawisz, który je otworzył, nie liczy się, dopóki nie zostanie puszczony.
- Wiersze: nagłówek otwiera grupę; ustawienie to suwak (od 0 do maksimum, z liczbą), przełącznik (słowo i pigułka), wybór (opcja, „n / liczba” i strzałki) albo przycisk opcji (kółko z kropką). Wyłączony wiersz jest blady i pomijany. Długa lista przewija się, z cienkim paskiem po prawej.
- Klawisze: góra i dół (krzyżak, gałka, strzałki, W i S) przesuwają i zawijają; lewo i prawo (krzyżak, gałka, strzałki, A i D) zmieniają wartość i powtarzają przy przytrzymaniu; zatwierdzenie przełącza przełącznik, przechodzi do następnej opcji wyboru albo zaznacza przycisk opcji; X (lub zachodni przycisk pada) przywraca wierszowi wartość domyślną; bumpery albo Q i E zmieniają moda; Esc, Backspace lub przycisk wstecz zamykają. Myszą można klikać wiersze, tor suwaka, strzałki, karty i podpowiedzi.
- Karty i ich wiersze są budowane w każdym ticku w `mods_menu.cpp` ze stanu samych modów, więc wartość zmieniona gdziekolwiek widać od razu. Karta Vice Patch ma filtry ekranu (`features/filters`), każdy to suwak od 0 (wyłączony) do 10 (filtr gry), a pod nimi nagłówek Aktualizacje z jednym przełącznikiem, „Sprawdzaj przy starcie”. To `updates=` w sekcji `[Vice Patch]` pliku `hexabyss-update.ini`, obok filtrów (1 włączone, 0 wyłączone), czytane przy starcie gry, więc zmiana liczy się od następnego uruchomienia. Plik objaśnia każde ustawienie w komentarzach (`src/settings_layout.cpp`), a wartość zmieniona tutaj zachowuje swoje objaśnienie.
- Słowa pochodzą z `strings.cpp`, w języku gry, tak jak wiersz wyjścia. Tłumaczenia są tego projektu.

Aby wypróbować kontrolki: włóż do folderu mods pusty plik o nazwie `vicepatch-preview.on` i uruchom grę ponownie. Druga karta, „Preview”, pokazuje wtedy każdy rodzaj wiersza z własnym stanem, który nie jest zapisywany.

Później: inne mody będą mogły dodać własne karty. Dziś ma ją tylko Vice Patch.
