# Aktualizowanie

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · **Polski** · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

Od wersji następnej po 0.1.0-alpha DLL potrafi zaktualizować się z poziomu gry. Najpierw pyta i nigdy nie restartuje gry.

## Co widzisz

Gdy gra startuje, DLL szuka nowszego wydania, zanim uruchomi się cokolwiek innego z moda. Manifest jest pobierany w tle podczas wczytywania gry, więc strona, jeśli jest, pojawia się, gdy tylko widać otwarcie gry. Jeśli jest, nad ekranem tytułowym pojawia się strona na pełny ekran, z modami do aktualizacji po lewej oraz szczegółami i informacjami o wydaniu wybranego po prawej. Skip-start i pozostałe poprawki czekają na twoją odpowiedź:

- **Aktualizuj wszystko** pobiera nowe pliki i umieszcza je na miejscu. Wiersz każdego moda pokazuje pasek w trakcie instalacji, potem znacznik lub wykrzyknik, a w tym czasie możesz przechodzić między modami. Po zakończeniu **Zamknij grę** zamyka grę, aby wczytała się nowa wersja, a **Graj dalej** wraca do gry, która jest już wczytana.
- **Później** zamyka stronę i przez dzień nie pyta ponownie.

Stroną można sterować klawiaturą, padem lub myszą, a gra nie widzi żadnych sygnałów, gdy strona jest otwarta. U dołu po lewej pasek kart językowych (strzałki w lewo i prawo, LB i RB na padzie albo kliknięcie) zmienia język strony. Zaczyna w języku gry, a wybór jest zapamiętywany.

Po udanej aktualizacji strona raz proponuje otworzyć repozytorium w przeglądarce, żebyś mógł dać mu gwiazdkę. Nic nie jest oznaczane za ciebie: tylko otwiera stronę.

Pliki są sprawdzane, zanim cokolwiek zostanie podmienione, a jeśli coś się nie uda, stare pliki zostają bez zmian.

Aby wyłączyć to wszystko, otwórz stronę Mods z menu pauzy i wyłącz „Sprawdzaj przy starcie” w sekcji Aktualizacje. Działa od następnego uruchomienia gry i wtedy nie jest wysyłane żadne żądanie: sprawdzanie jest pomijane, zanim zostanie otwarte jakiekolwiek połączenie. Przełącznik to `updates=0` w sekcji `[Vice Patch]` pliku `hexabyss-update.ini`, razem z innymi wyborami moda. To, co wybrałeś (język, „później” każdego moda, czy zaproponowano gwiazdkę), jest trzymane w `hexabyss-update.ini` w tym samym folderze.

Jedyne żądanie idzie do GitHuba, więc GitHub widzi twój adres IP i ogólną nazwę klienta. Nic więcej nie jest wysyłane.

## Jak to działa

1. Najnowsze wydanie w repozytorium moda ma `update.json` (manifest) i `update.json.sig`. Manifest zawiera nazwę moda, wersję, tag wydania, opcjonalnie informacje o wydaniu oraz dla każdego pliku nazwę, załącznik wydania, z którego pochodzi, SHA-256 i rozmiar. Informacje to jeden tekst albo po jednym na język (do 16 języków, tak długie, jak pozwala 128 KiB manifestu); strona pokazuje tekst w języku gracza, a jeśli go nie ma, ten sam język z innego regionu, a potem angielski. Wiersz może zaczynać się znacznikiem przypisującym go do sekcji: `[new]` (Nowości), `[better]` (Ulepszenia), `[fix]` (Poprawki) lub `[thanks]` (Podziękowania). Strona sama pisze tytuły sekcji w języku gracza, pokazuje tylko sekcje z wierszami i przewija się, gdy informacje są długie (strzałki, krzyżak lub gałka albo kółko myszy). Wiersz bez znacznika jest pokazywany jako zwykły tekst nad sekcjami.
2. DLL pobiera oba pliki, sprawdza podpis wbudowanym kluczem publicznym i ignoruje wydanie, jeśli nie jest podpisane, nie dotyczy tego moda lub nie jest nowsze od zainstalowanej wersji.
3. Po zgodzie każdy plik jest pobierany, a jego rozmiar i SHA-256 porównywane z manifestem.
4. Załadowanej DLL nie da się w Windows nadpisać ani usunąć, ale można zmienić jej nazwę. Więc `VicePatch.dll` staje się `VicePatch.dll.old`, nowy plik przejmuje nazwę, a `.old` jest usuwany przy następnym starcie gry. Jeśli któryś krok się nie uda, wykonane już kroki są cofane.

### Bezpieczeństwo

- Podpis to ECDSA P-256 nad SHA-256 manifestu, sprawdzany kryptografią samego Windows. Przejęcie konta GitHub nie wystarczy, by rozesłać aktualizację: klucz prywatny jest na komputerze opiekuna, nie na GitHubie.
- Tylko HTTPS, tylko `github.com/<the mod's repository>/releases/`, tylko nazwy plików złożone z liter, cyfr i `. _ -`, bez folderów.
- Wersja nie wyższa od zainstalowanej jest ignorowana, więc stary podpisany manifest nie może nikogo cofnąć.
- Jeśli zmieniono nazwę DLL, aktualizacje pozostają wyłączone, bo aktualizacja zostawiłaby drugą kopię obok tej o zmienionej nazwie.

### Kilka modów

Mody z tym modułem znajdują się nawzajem w grze przez nazwany blok pamięci (nazwany od procesu). Pierwszy uruchomiony jest liderem: sprawdza wszystkie zarejestrowane mody i pokazuje jedną stronę ze wszystkimi aktualizacjami. Pozostałe tylko się rejestrują. Każda aktualizacja jest weryfikowana kluczem moda, do którego należy. Własny przełącznik moda (`updates=0` w jego sekcji `hexabyss-update.ini`) sprawia, że ten mod nie jest sprawdzany. Lider sprawdza za wszystkich, więc gdy jego przełącznik jest wyłączony, w tej grze nic nie jest sprawdzane.

## Wydawanie (opiekunowie)

Jednorazowo: `powershell -File scripts\sign-update.ps1 -NewKey`. Zapisuje klucz prywatny w `%USERPROFILE%\update-key.json` (albo w pliku wskazanym w `UPDATE_KEY_FILE`, jeśli jest ustawiona) i wypisuje klucz publiczny do `src/features/update/config.h`. Zrób kopię zapasową klucza prywatnego i trzymaj go poza wszystkimi repozytoriami. Jeśli zginie, zainstalowanych kopii nigdy już nie da się zaktualizować, bo ufają tylko staremu kluczowi publicznemu.

Dla każdego wydania:

1. Ustaw `kVersion` w `src/features/update/config.h` i uruchom `build.bat`.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, dodając `-Notes` dla informacji o wydaniu: tekst albo `@{ en = '...'; 'pt-BR' = '...' }` po jednym na język. Tabela tekstów działa tylko, gdy skrypt jest uruchamiany z wiersza PowerShell (`.\scripts\sign-update.ps1 ...`), a nie przez `powershell -File`, które zamienia ją w napis.
3. Utwórz `VicePatch.zip` jak wcześniej.
4. Utwórz wydanie z tagiem `v<version>` i wgraj `VicePatch.zip`, `update.json`, `update.json.sig` i `VicePatch.dll.upd`.

Wydanie nie może być oznaczone jako przedpremierowe: „latest” GitHuba je pomija, a DLL czyta `releases/latest`.

## Dodanie modułu do innego moda

Skopiuj `src/shared/update/`, wywołaj `update::start` z nazwą, repozytorium, wersją, folderem, listą plików i kluczem publicznym moda (z hooka `start` moda, po starcie gry) i steruj stroną z pętli samego moda (zobacz `src/features/update/update_feature.cpp`). Moduł niczego nie rysuje. Pokazywana jest tylko strona lidera, więc pozostałe mody nie potrzebują własnego ekranu.

## Testy

`test.bat` buduje i uruchamia `tests\update_test.cpp`: wersje, czytnik JSON, hashe i podpisy, podmianę plików łącznie z załadowaną DLL, cofanie po błędzie, wybór lidera, wybór informacji o wydaniu według języka.

Aby wypróbować ekrany w grze bez wydania, zbuduj z `set CL=-DVP_UPDATE_FAKE` przed `build.bat`. Taka wersja udaje, że dwa mody mają aktualizację, a instalacja trwa pięć sekund, z jednym sukcesem i jedną porażką. Usuń `hexabyss-update.ini`, aby znów zobaczyć stronę po wybraniu Później lub po propozycji gwiazdki.
