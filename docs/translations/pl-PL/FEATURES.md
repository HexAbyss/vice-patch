# Funkcje

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · **Polski** · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Wszystko, co robi Vice Patch, po jednej sekcji na funkcję. Każda funkcja ma też README w swoim folderze w `src/features/` ze szczegółami działania.

| Funkcja | Co robi |
|---|---|
| [Wyjdź z gry](#wyjdź-z-gry) | wiersz „Wyjdź z gry” na końcu menu pauzy |
| [Strona Mods](#strona-mods) | wiersz „Mods” nad wyjściem i strona z ustawieniami każdego moda |
| [Filtry ekranu](#filtry-ekranu) | usuwa winietę, odcień, ziarno, efekty obiektywu i mgiełkę upału z gry |
| [Pominięcie startu](#pominięcie-startu) | sam przechodzi ciemny ekran tytułowy |
| [Wskaźnik przy padzie](#wskaźnik-przy-padzie) | ukrywa wskaźnik myszy, gdy używany jest pad |

Język gry jest czytany z tekstu jej menu pauzy, więc wiersz Wyjdź z gry i jego pytanie podążają za językiem ustawionym w grze.

## Wyjdź z gry

Menu pauzy nie pozwala wyjść z gry. Ta funkcja dodaje wiersz na końcu listy, po Mods.

- Zaznacz go, schodząc z Mods w dół lub z Mapy w górę, krzyżakiem, gałką lub strzałkami. Kliknięcie też działa.
- Podświetlenie samej gry schodzi z wiersza, na którym było, więc tylko jeden wiersz wygląda na zaznaczony.
- Zatwierdzenie otwiera pytanie w stylu pytań o zapis i wczytanie z gry. Tak zamyka okno gry tak jak przycisk zamykania; Nie wraca do menu.
- Podpowiedzi pokazują litery Xbox, symbole PlayStation albo klawisze, zależnie od tego, czego użyłeś ostatnio.
- Dopóki pytanie jest na ekranie, gra nie dostaje sygnałów, więc odpowiedź nie wciska też przycisku w menu.

Szczegóły: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.pl-PL.md).

## Pominięcie startu

Gra otwiera się na ciemnym ekranie i czeka na przycisk. Łatka wie z pamięci gry, że ten ekran jest widoczny, i wciska przycisk za ciebie, najpierw padem, a awaryjnie klawiszem Shift. Potem gra pokazuje podpowiedzi twojego urządzenia (pad PlayStation lub Xbox).

Szczegóły: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.pl-PL.md).

## Wskaźnik przy padzie

Wskaźnik myszy zostaje na ekranie, gdy grasz padem. Jest ukrywany przy pierwszym sygnale z pada i wraca przy pierwszym użyciu klawiatury lub myszy. Na ekranie tytułowym pozostaje ukryty przy każdym urządzeniu.

Szczegóły: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.pl-PL.md).

## Strona Mods

Wiersz „Mods” znajduje się nad „Wyjdź z gry” na końcu menu pauzy. Zatwierdzenie (lub kliknięcie) otwiera stronę zrobioną jak strona Ustawień gry: mody to karty u góry, ustawienia wybranego moda to wiersze po lewej, a po prawej jest uwaga o zaznaczonym wierszu.

- Góra i dół zmieniają wiersz, lewo i prawo zmieniają wartość (przytrzymane powtarzają), bumpery albo Q i E zmieniają moda, przycisk lub klawisz X przywraca wierszowi wartość domyślną, a Wstecz zamyka stronę.
- Wszystko można też klikać. Strona ma suwaki, przełączniki, wybory i przyciski opcji w stylu gry.
- Karta Vice Patch ma filtry ekranu, a pod nimi „Sprawdzaj przy starcie” (Aktualizacje). Wybory są trzymane w `hexabyss-update.ini`, który objaśnia każdy w komentarzach, jeśli wolisz edytować go ręcznie.
- Strona jest w języku gry i zakrywa menu pauzy, gdy jest otwarta; gra nie dostaje w tym czasie sygnałów.

Szczegóły: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.pl-PL.md).

## Filtry ekranu

Gra nakłada ciemną winietę na brzegi i górę ekranu, ciepły żółtozielony odcień na obraz, a w niektórych efektach ziarno, kolorowe obwódki i zniekształcenie obiektywu oraz mgiełkę upału nad gorącym podłożem. Każdy ma suwak na karcie Vice Patch na stronie Mods: 0 go usuwa, 10 zostawia filtr gry (domyślnie). Wybór jest zapamiętywany.

Szczegóły: [src/features/filters/README.md](../../../src/features/filters/docs/README.pl-PL.md).
