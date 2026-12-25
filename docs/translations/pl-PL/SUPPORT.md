# Pomoc

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · **Polski** · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Coś nie działa

1. Sprawdź, czy `VicePatch.dll` jest w folderze `mods` (w launcherze: **Mods > Open folder**) i czy uruchomiłeś grę po skopiowaniu.
2. W launcherze zajrzyj do **Mods** i **Console**. Mod powinien być oznaczony jako załadowany.
3. Otwórz `VicePatch.log` obok DLL. Mówi, jaką wersję gry znalazł i w jakim stanie było menu pauzy. Jeśli wersja nie zostanie rozpoznana, DLL celowo nic nie robi.
4. Zamknij grę przed podmianą DLL. Windows blokuje plik, dopóki gra działa.
5. Jeśli gra się wysypuje, nie uruchamia albo coś wygląda źle, spróbuj raz tylko z Vice Patch: wyjmij wszystkie inne mody z folderu `mods` (przenieś je gdzie indziej), zostaw `VicePatch.dll` i uruchom grę. Jeśli działa, przywracaj pozostałe mody po jednym, za każdym razem uruchamiając grę, aż problem wróci. Ostatnio dodany to ten, który nie dogaduje się z Vice Patch.

## Nadal nie działa

Otwórz [zgłoszenie błędu](https://github.com/HexAbyss/vice-patch/issues/new/choose) i dołącz `VicePatch.log`, wersję launchera i wersję Vice Patch. Napisz, jakich innych modów używasz i czy problem występuje też z samym Vice Patch w folderze `mods` (krok 5 powyżej). Jeśli znalazłeś mod, z którym się nie dogaduje, podaj jego nazwę: dzięki temu da się to naprawić dla wszystkich.

## Inne pytania

Pytania o to, co ta łatka naprawia albo jak się ją buduje, trafiają do [zgłoszeń](https://github.com/HexAbyss/vice-patch/issues).
