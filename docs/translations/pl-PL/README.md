# Vice Patch

Poprawki i drobne dodatki w jednej bibliotece DLL. Potraktuj to jak nieoficjalną łatkę: każda poprawka ma własny folder i można ją czytać osobno.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · **Polski** · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## Instalacja

1. Pobierz [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Rozpakuj do folderu `mods` (w launcherze: **Mods > Open folder**). Archiwum ma `VicePatch.dll` i licencję na najwyższym poziomie, więc rozpakuj je prosto do `mods`.
3. Uruchom grę.

Bez instalatora, bez wiersza polecenia, bez dodatkowego folderu. Aby usunąć, skasuj `VicePatch.dll`.

Kolejne wersje mogą aktualizować się same: biblioteka szuka nowej wersji przy uruchomieniu gry, a po wczytaniu gry pokazuje pełnoekranową stronę, która pyta przed zainstalowaniem czegokolwiek. Aby to wyłączyć, przełącz „Sprawdzaj przy starcie” w sekcji Aktualizacje na stronie Mods w menu pauzy; po wyłączeniu nie jest wysyłane żadne żądanie. Szczegóły są w [docs/UPDATING.md](UPDATING.md).

## Co robi

- **Wyjdź z gry:** wiersz „Wyjdź z gry” na końcu menu pauzy, w języku gry, który otwiera ekran samej gry: zapisz i wyjdź, anuluj albo wyjdź bez zapisywania (przytrzymując). Gdy launcher wskaże swój folder danych, „Zapisz i wyjdź” przed zamknięciem sprawdza, czy pojawił się w nim nowy autozapis.
- **Strona Mods:** wiersz „Mods” nad „Wyjdź z gry” otwiera ekran Ustawień samej gry z kartą Vice Patch, która wyłącza filtry ekranu gry i ma przełącznik sprawdzania aktualizacji.
- **Filtry ekranu:** ciemna winieta, żółtozielony odcień, ziarno filmowe, efekty obiektywu i mgiełka upału, każdy osłabiany lub wyłączany na stronie Mods.
- **Pomijanie startu:** samo przechodzi przez ciemny ekran tytułowy. W natywnych launcherach z załadowanym TrueKeys awaryjna obsługa z klawiatury wciska Enter, aby zaakceptować profil. Działający pad nadal ma pierwszeństwo.
- **Kursor przy padzie:** gdy grasz na padzie, wskaźnik myszy nie pojawia się już w grze. Wraca przy pierwszym użyciu klawiatury lub myszy.
- **Wibracje:** przy grze na padzie własne ekrany moda odpowiadają na każdy ruch i wybór krótkim impulsem.
- **Aktualizacje:** pełnoekranowa strona informuje w grze o nowej wersji i instaluje ją, jeśli się zgodzisz. Ma własny wybór języka.

[docs/FEATURES.md](FEATURES.md) opisuje każdą z funkcji.

Vice Patch sprawdza, czy w menu pauzy jest wiersz Ustawienia, zanim doda Mods i Wyjdź z gry. Dzięki temu opisy i liczniki przedmiotów w sklepach nie pojawiają się po kilka razy, gdy Vice Patch sam dodaje wiersze.

Vice Patch działa z padami Xbox i PlayStation (DualSense) oraz z klawiaturą i myszą. Pad PlayStation nie potrzebuje Steam, aby poruszać się po wierszach Mods i Wyjdź z gry: Vice Patch odczytuje go z tego, co czyta sama gra. To samo dotyczy launchera, który tworzy z gry własny program dla Windows. Taki launcher może też sam przejść ekran tytułowy albo dodać własną pozycję wyjścia. Vice Patch wyłącza jedno i drugie przy wczytaniu, żeby każda z tych rzeczy działa się raz. Razem z pierwszą wyłącza się szybsze pierwsze wczytywanie launchera.

## Logi

Biblioteka zapisuje obok siebie `VicePatch.log`, a log z poprzedniego uruchomienia zachowuje jako `VicePatch.previous.log`. Zawierają znalezioną wersję i język, stan menu pauzy oraz, w wierszach zaczynających się od `diagnostic:`, wersję Windows, pliki w folderze mods (nazwy i rozmiary) i liczbę innych modułów wczytanych w procesie gry, wraz z liczbą tych, które są znane z podpinania się pod gry. Nie są zapisywane nazwy folderów, nazwy programów ani inne dane osobowe i nic nie opuszcza Twojego komputera. Dołącz logi do zgłoszenia błędu i napisz, jakich innych modów używasz. Jeśli gra się zawiesza lub coś wygląda źle, spróbuj raz tylko z `VicePatch.dll` w folderze `mods`. Jeśli działa, przywracaj pozostałe mody po jednym, aż znajdziesz ten, który się z nim nie dogaduje, i daj nam znać, który to. Kroki są w [SUPPORT.md](SUPPORT.md).

## Budowanie

Visual Studio lub Build Tools z „Desktop development with C++”, potem `build.bat`. Biblioteka powstaje w `build\dist\VicePatch.dll`. Kod jest opisany w [docs/DEVELOPING.md](DEVELOPING.md).

Autorzy modów, którzy chcą dodać wiersz do menu pauzy, mogą skorzystać z [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md), aby wiersze różnych modów działały razem.

## Współtworzenie

Coś w grze działa źle? Załóż issue. Wiesz, jak to naprawić? Wyślij pull request. Jedno i drugie jest mile widziane, a [CONTRIBUTING.md](CONTRIBUTING.md) wyjaśnia, jak to zrobić. Zobacz też [SUPPORT.md](SUPPORT.md) i [SECURITY.md](SECURITY.md). Wszyscy uczestnicy przestrzegają [Kodeksu postępowania](CODE_OF_CONDUCT.md).

## Licencja

MIT, zobacz [LICENSE](../../../LICENSE).
