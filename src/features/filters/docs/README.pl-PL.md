# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · **Polski** · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Usuwa filtry ekranu gry: ciemną winietę, żółtozielony odcień, ziarno filmowe, efekty obiektywu (kolorowe obwódki i zniekształcenie) oraz mgiełkę upału. Każdy zachowuje część filtra samej gry, od 0 (wyłączony) do 100 (filtr gry, domyślnie).

- Timecycle gry daje w każdej klatce tablicę liczb float i nakłada na nią swoje modyfikatory. Hook na tę aktualizację wykonuje kod samej gry, a potem trzyma każdą wartość filtra na wartości neutralnej albo na neutralnej powiększonej o zachowaną część tego, co dała gra (`filters.cpp`). Dzięki temu filtr tylko osłabiony nadal podąża za pogodą.
- Wartości są znajdowane po hashu joaat ich nazw w tabeli nazw samej gry (26 wartości w 5 filtrach). Wartości każdego filtra są wymienione w `kVars`.
- Adresy pochodzą z obsługiwanej wersji; pierwsze bajty funkcji są sprawdzane przed założeniem hooka, a hook nie jest instalowany, dopóki tabela nazw jest pusta. Bez dopasowania filtry nic nie robią. Liczy się też funkcja, na którą inny mod założył już hook: hook filtrów trafia przed niego i działają oba.
- Wybory są trzymane w sekcji `[Vice Patch]` pliku `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` i `heatHaze`, każdy to liczba od 0 do 100. Po każdej wartości jest uwaga, co robi, więc plik można edytować ręcznie: zmień liczbę i uruchom grę ponownie albo użyj suwaków na stronie Mods.
