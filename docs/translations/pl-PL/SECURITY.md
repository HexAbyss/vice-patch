# Bezpieczeństwo

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · **Polski** · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch to DLL działająca wewnątrz procesu gry, więc luka w niej może mieć znaczenie. Zgłoś ją prywatnie.

## Zgłaszanie

Użyj **Security > Report a vulnerability** na stronie tego repozytorium na GitHubie. Nie otwieraj w tej sprawie publicznego zgłoszenia. Napisz, co znalazłeś, jak to odtworzyć i której wersji używałeś.

Opiekun odpowie, gdy tylko będzie mógł, i powie, co jest planowane. To mały projekt, więc nie ma stałego czasu odpowiedzi.

## Co wchodzi w zakres

- Kod w tym repozytorium (`src/` i skrypt budujący).
- To, co DLL robi z procesem gry: pamięć, którą czyta i zapisuje, wejście, które wstrzykuje, i okno, które rysuje.

## Jak zadbać o siebie jako użytkownik

- Pobieraj tylko z wydań tego repozytorium albo zbuduj sam.
- Instaluj tylko te inne mody, którym ufasz. Działają w grze tak jak ten.
- Łatka służy wyłącznie do gry offline.
