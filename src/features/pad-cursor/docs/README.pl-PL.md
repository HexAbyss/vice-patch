# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · **Polski** · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Wskaźnik myszy zostaje na ekranie, gdy używany jest pad. Ta funkcja ukrywa go przy pierwszym sygnale z pada i pokazuje ponownie przy pierwszym użyciu klawiatury lub myszy, tak jak gra już przełącza swoje podpowiedzi między padem a klawiaturą.

- Urządzenie pochodzi z `shared/devices.cpp`, który sam obserwuje prawdziwe sygnały: klawiaturę i mysz przez hooki niskiego poziomu (sygnały wstrzykiwane przez inny program, jak mysz, którą launcher tworzy z gałki na mapie, się nie liczą), a pady przez XInput i Windows.Gaming.Input. Wskaźnik jest ukryty, gdy ostatni prawdziwy sygnał pochodził z pada, i widoczny, gdy z klawiatury lub myszy (`shared/input.cpp`).
- Inne funkcje mogą wymusić ukrycie wskaźnika przez `input::hidePointer` (skip-start robi to na ekranie tytułowym).
- Wskaźnik jest ustawiany na brak przez hook w wątku okna gry, po każdym `WM_SETCURSOR` (`pad_cursor.cpp`).
