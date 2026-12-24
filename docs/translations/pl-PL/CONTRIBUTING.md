# Jak pomóc

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · **Polski** · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Dziękujemy za pomoc. Vice Patch to jedna biblioteka DLL z poprawkami i drobnymi dodatkami do gry. Każda poprawka ma własny folder, więc wkład to zwykle jeden folder i jedna linijka na liście.

## Coś w grze działa źle?

Nie musisz pisać kodu. Jeśli gra zachowuje się źle, a łatka mogłaby to naprawić, [otwórz zgłoszenie](https://github.com/HexAbyss/vice-patch/issues/new/choose) z formularzem „Fix or feature suggestion”. Napisz, w którym miejscu gry to się dzieje, co widzisz i czego się spodziewałeś. Pomaga film lub zrzut ekranu, a także `VicePatch.log`, jeśli w grę wchodzi łatka.

## Masz poprawkę?

Wyślij pull request. Nowa poprawka to folder w `src/features/<name>/` z plikiem `README.md` i jedna linijka w `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) pokazuje układ kodu, a poniższe kroki obejmują resztę. Jeśli nie masz pewności, czy pomysł pasuje, najpierw otwórz zgłoszenie i zapytaj.

## Gdzie trafia zmiana

- **Poprawka lub drobny dodatek do gry:** tutaj, jako folder funkcji w `src/features/`.
- **Tłumaczenia wiersza wyjścia:** tutaj, w `src/features/exit-game/strings.cpp`. Z tekstem samej gry sprawdzono tylko portugalski (Brazylia) i angielski, więc poprawka od rodzimego użytkownika, który ma grę w tym języku, jest mile widziana.

## Zanim zaczniesz

1. Zajrzyj do [otwartych zgłoszeń](https://github.com/HexAbyss/vice-patch/issues). Jeśli nie ma tam twojego pomysłu, otwórz zgłoszenie i napisz, co planujesz.
2. Pracuj na gałęzi o nazwie `feat/...` lub `fix/...`. Nie commituj do `main`.
3. Niech pull request będzie mały i dotyczy jednej rzeczy.

## Czego musi przestrzegać każda zmiana

- Tylko offline. Nic tutaj nie może dotykać gry online.
- Jedna DLL, bez instalatora i dodatkowych plików dla użytkownika. Instalacja to nadal „skopiuj jeden plik do `mods`”.
- Żadnych plików gry, kluczy ani wyodrębnionych zasobów w repozytorium. Zrzuty ekranu działającej łatki są w porządku.
- Funkcja ma własny folder z plikiem `README.md`. Kod potrzebny drugiej funkcji przenosi się do `src/shared/`; do tego czasu zostaje w funkcji.
- Kod, dokumentację i opisy commitów pisz po angielsku.

## Budowanie

Potrzebujesz Visual Studio lub Build Tools z pakietem „Desktop development with C++”. W folderze repozytorium:

```
build.bat
```

Powstaje `build\dist\VicePatch.dll`. Przy zamkniętej grze skopiuj ją do folderu `mods` i wypróbuj zmianę w grze. [docs/DEVELOPING.md](DEVELOPING.md) objaśnia układ kodu.

## Otwieranie pull requesta

- Napisz, co się zmieniło i dlaczego oraz jak to sprawdziłeś. Jeśli nie uruchomiłeś tego w grze, napisz to.
- Powiąż zamykane zgłoszenie przez `Closes #N`.
- Wypełnij szablon pull requesta.

Opiekun przegląda i scala. Prosimy nie scalać własnego pull requesta.

## Testowanie

Dobry raport z testów jest tak samo przydatny jak poprawka. Podaj wersję gry i launchera, co zrobiłeś i co zobaczyłeś, i dołącz `VicePatch.log` (oraz `VicePatch.previous.log`, gdy chodzi o poprzednie uruchomienie).

Wnosząc wkład, zgadzasz się na publikację swojej pracy na [licencji MIT](../../../LICENSE) i na przestrzeganie [Kodeksu postępowania](CODE_OF_CONDUCT.md).
