# update

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · **Polski** · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Proponuje nowsze wydanie na pełnoekranowej stronie, instaluje je i pokazuje, jak poszło. Sprawdzanie, pobieranie i podmiana plików są w `src/shared/update/`; jak to wszystko działa, opisuje [docs/UPDATING.md](../../../../docs/translations/pl-PL/UPDATING.md).

## Kiedy się pojawia

Start gry ma dwa bloki (`Feature::first`, uruchamiane przez `main.cpp`). Pierwszy zaczyna się, gdy gra wystartowała (`shared/gamestart.cpp`: widać komponent HUD z otwarcia gry), i zawiera aktualizator (oraz pad cursor, który tylko ukrywa wskaźnik): szuka wydania i, jeśli jest, pokazuje stronę nad ekranem tytułowym. Drugi blok, czyli wszystkie pozostałe funkcje (skip-start, Wyjdź z gry), zaczyna się dopiero po zakończeniu pierwszego: nie ma aktualizacji, gracz wybrał Później lub Graj dalej albo aktualizacja się skończyła. Jeśli gracz zamknie grę, nic więcej nie działa.

Kolejność ma znaczenie, bo gra wczytuje się dwa razy. Strona pojawia się nad pierwszym wczytywaniem. Drugie, po przejściu ekranu tytułowego, zakrywa każde nasze okno, które jeszcze jest otwarte, jakiekolwiek by było. Nic więc nie może przejść ekranu tytułowego, gdy strona jest otwarta, a strona znika, zanim skip-start wciśnie swój przycisk.

Jeśli gracz wyłączył sprawdzanie (`updates=0` w sekcji moda w `hexabyss-update.ini`, `[Vice Patch]` razem z filtrami, zapisywanej przez stronę Mods), `update::checksOff` mówi to przed wszystkim innym: `prefetch` nie wysyła żądania, a `start` nie rozpoczyna sprawdzania, więc pierwszy blok kończy się od razu.

Samo sprawdzanie zaczyna się wcześniej: po wczytaniu DLL `update::prefetch` pobiera w tle manifest moda. Gra wczytuje się kilka sekund, więc gdy zaczyna się pierwszy blok, odpowiedź jest gotowa i blok czeka tylko swoją sekundową pauzę (w tym czasie rejestrują się inne mody z tym modułem). Jeśli wczesne pobranie nie dało poprawnej odpowiedzi (jeszcze brak sieci), sprawdzanie pobiera ponownie.

Drugi blok nie czeka dłużej niż 15 sekund na sprawdzanie bez odpowiedzi (brak sieci, powolny GitHub): strona jest w tej sesji pomijana i gra idzie dalej.

## Strona

Zachód słońca z sylwetkami palm, rysowany w kodzie z dwóch masek (`src/shared/palms_data.cpp`), ułożony jak ekran zapisu w grze: tytuł u góry po lewej, mody po lewej, szczegóły i informacje o wydaniu wybranego moda po prawej, podpowiedzi u dołu po prawej. To przezroczyste okno nad całym oknem gry, które nigdy nie przejmuje fokusu i ukrywa sterowanie przed grą, dopóki jest otwarte.

Narysowanie nieba zajmuje kilkaset milisekund, więc jest rysowane raz dla każdego rozmiaru okna, a potem kopiowane. Jeśli jakieś okno znajdzie się nad stroną, wraca ona na wierzch i zapisuje to w logu.

Kroki:

1. **Pytanie:** jeden wiersz na moda z zainstalowaną i nową wersją. Zatwierdzenie aktualizuje; wstecz oznacza później (przez dzień nie pyta ponownie).
2. **Aktualizowanie:** gdy mod się instaluje, jego wiersz pokazuje, ile już dotarło, i pasek na dole; mod czekający na swoją kolej ma pusty pierścień; gotowy mod ma morski znacznik, a nieudany pomarańczowy wykrzyknik. Szczegóły po prawej mówią to samo słowami. Zaznaczenie można w każdej chwili przenosić między modami. Wstecz ukrywa stronę, a aktualizacja trwa dalej.
3. **Wynik:** „uruchom grę ponownie, aby dokończyć” albo że nic nie zostało zmienione. Zamknij grę kończy grę (proces jest kończony, gdy tylko zniknie okno gry, albo po 10 sekundach), graj dalej ukrywa stronę. Po udanej aktualizacji trzecia podpowiedź proponuje otworzyć repozytorium w przeglądarce, żeby dać mu gwiazdkę. Jest to proponowane raz na moda: `star=1` w sekcji moda w `hexabyss-update.ini` sprawia, że nie wraca.

## Język

Strona zaczyna w języku gry (ustawienie launchera, inaczej język Windows, inaczej to, co pokazuje menu pauzy), a gracz może go zmienić na pasku kart u dołu po lewej, w stylu pasków kart z gry: strzałki w lewo i prawo, LB i RB (L1 i R1 na PlayStation) albo kliknięcie karty lub przycisków na końcach. Ma 13 języków, które oferuje launcher. Wybór jest zapisywany jako `language=` w `hexabyss-update.ini` i dotyczy własnych ekranów modów; wiersz Wyjdź z gry nadal podąża za językiem gry.

Teksty strony są w `strings.cpp` (tłumaczenia są tego projektu). Informacje o wydaniu pochodzą z manifestu, po jednym tekście na język, gdy opiekun je dostarczy. Każdy wiersz może zaczynać się od `[new]`, `[better]`, `[fix]` lub `[thanks]`; strona grupuje wiersze pod tymi tytułami (tytuły są w `strings.cpp`), w tej kolejności, i pomija puste grupy. Zobacz docs/UPDATING.md.

`config.h` zawiera nazwę, repozytorium, wersję i klucz publiczny. Jeśli DLL nie nazywa się `VicePatch.dll`, aktualizacje pozostają wyłączone.
