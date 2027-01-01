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
| [Wibracje](#wibracje) | pad odpowiada na to, co robisz na ekranach Vice Patch |

Mod odczytuje język ustawiony w grze, więc wiersz Wyjdź z gry i jego ekran wyjścia są w tym języku. Jeśli tego ustawienia nie da się odczytać, język rozpoznawany jest po słowach z menu pauzy.

## Wyjdź z gry

Menu pauzy nie pozwala wyjść z gry. Ta funkcja dodaje wiersz na końcu listy, po Mods.

- Zaznacz go, schodząc z Mods w dół lub z Mapy w górę, krzyżakiem, gałką lub strzałkami. Kliknięcie też działa.
- Podświetlenie samej gry schodzi z wiersza, na którym było, więc tylko jeden wiersz wygląda na zaznaczony.
- Zatwierdzenie otwiera pełnoekranowy komunikat samej gry z opcjami "Zapisz i wyjdź", "Anuluj" i "Wyjdź bez zapisywania". Ostatnią trzeba przytrzymać, więc krótkie wciśnięcie nic nie robi. Anuluj wraca do menu pauzy, a wyjście zamyka okno gry tak jak przycisk zamykania.
- "Zapisz i wyjdź" zamyka grę dopiero po sprawdzeniu nowego zapisu na dysku; gdy nie ma znalezionego folderu zapisów, po zakończeniu zapisywania przez grę. Jeśli zapis nie zostanie potwierdzony, gra pozostaje otwarta, a ekran pozwala spróbować ponownie, anulować albo wyjść bez zapisywania.
- Gdy ekranu gry nie da się użyć, Vice Patch rysuje własne pytanie z odpowiedziami tak i nie. Jego podpowiedzi pokazują litery Xbox, symbole PlayStation albo klawisze, zależnie od tego, czego użyłeś ostatnio, a dopóki jest na ekranie, gra nie dostaje sygnałów.

Szczegóły: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.pl-PL.md).

## Pominięcie startu

Gra otwiera się na ciemnym ekranie i czeka na przycisk. Łatka wie z pamięci gry, że ten ekran jest widoczny, i wciska przycisk za ciebie, najpierw padem, a awaryjnie klawiszem: Shift albo, w natywnych launcherach z TrueKeys, Enter. Potem gra pokazuje podpowiedzi twojego urządzenia (pad PlayStation lub Xbox).

Szczegóły: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.pl-PL.md).

## Wskaźnik przy padzie

Wskaźnik myszy zostaje na ekranie, gdy grasz padem. Jest ukrywany przy pierwszym sygnale z pada i wraca przy pierwszym użyciu klawiatury lub myszy. Na ekranie tytułowym pozostaje ukryty przy każdym urządzeniu.

Szczegóły: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.pl-PL.md).

## Strona Mods

Wiersz „Mods” znajduje się nad „Wyjdź z gry” na końcu menu pauzy. Zatwierdzenie (lub kliknięcie) otwiera ekran Ustawień samej gry z jedną kartą, Vice Patch: filtry ekranu, a pod nimi „Sprawdzaj przy starcie” (Aktualizacje).

- Gra rysuje i obsługuje ten ekran tak jak resztę Ustawień, z uwagą o zaznaczonym wierszu i podpowiedziami przycisków. Teksty są w języku gry.
- Przycisk gry przywracający wartość domyślną przywraca zaznaczony wiersz, a przywracający wszystko przywraca każdy wiersz: filtry na 10 (jak w grze) i włączone sprawdzanie aktualizacji. Ustawienia gry nie są ruszane.
- Wybory są od razu zapisywane w `hexabyss-update.ini`, który objaśnia każdy w komentarzach, jeśli wolisz edytować go ręcznie.
- Gdy ekranu gry nie da się użyć (na przykład po aktualizacji gry), Vice Patch rysuje własną stronę w tym samym stylu, z tymi samymi ustawieniami. Na niej bumpery albo Q i E zmieniają moda, przycisk lub klawisz X przywraca wierszowi wartość domyślną, a Wstecz zamyka stronę.

Szczegóły: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.pl-PL.md).

## Filtry ekranu

Gra nakłada ciemną winietę na brzegi i górę ekranu, ciepły żółtozielony odcień na obraz, a w niektórych efektach ziarno, kolorowe obwódki i zniekształcenie obiektywu oraz mgiełkę upału nad gorącym podłożem. Każdy ma suwak na karcie Vice Patch na stronie Mods: 0 go usuwa, 10 zostawia filtr gry (domyślnie). Wybór jest zapamiętywany.

Szczegóły: [src/features/filters/README.md](../../../src/features/filters/docs/README.pl-PL.md).

## Wibracje

Gdy grasz na padzie, własne ekrany Vice Patch odpowiadają krótkim impulsem silników.

- Strona Mods, gdy rysuje ją sam mod: impuls przy otwarciu, przy każdym przejściu między wierszami, przy każdej zmianie wartości i przy cofaniu. L1 (LB) czuć po lewej stronie pada, R1 (RB) po prawej.
- Wyjdź z gry: impuls, gdy otwiera się ekran wyjścia i przy każdym wyborze, oraz drugi, jeśli zapis nie zostanie potwierdzony.
- Strona aktualizacji: podwójny impuls, gdy się pojawia, impuls przy każdym wyborze i jeden na końcu, który mówi, czy aktualizacja się udała.
- Klawiatura i mysz nigdy nie wprawiają pada w wibracje i nie ma ustawienia, które by je wyłączało.
- Przewidziane dla padów Xbox, DualSense, DualSense Edge i DualShock 4, przez USB lub Bluetooth. Na razie sprawdzone na DualSense przez USB.

Szczegóły: [DEVELOPING.md](DEVELOPING.md).
