# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · **Polski** · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Gra otwiera się na ciemnym ekranie z dwiema podpowiedziami u dołu (wybór konta i „Player”) i nic nie robi, dopóki gracz nie wciśnie przycisku. Ta funkcja wciska przycisk za gracza.

Ta funkcja zaczyna działać po zamknięciu strony aktualizatora. Przez `shared/gamestart.cpp` sprawdza HUD ekranu tytułowego, fokus okna i stan pauzy. Gra ignoruje wejście przez pierwsze sekundy, więc próba jest powtarzana co pół sekundy, dopóki ekran tytułowy jest widoczny, najwyżej 120 razy. Na tym ekranie wskaźnik pozostaje ukryty.

Gdy tabela wejścia launchera jest dostępna i pad jest podłączony, `inputblock::press` dodaje A do odczytu z pada, więc gra startuje w trybie pada. W przeciwnym razie funkcja przez `SendInput` wciska Shift. W natywnych launcherach z załadowanym TrueKeys wciska zamiast niego Enter. Standardowe przypisania menu w TrueKeys mapują Enter i lewy przycisk myszy na spację, która akceptuje profil. Własne przypisanie klawisza Enter może to zmienić.

Ścieżka klawiaturowa przed wysłaniem klawisza sprawdza, czy okno gry nadal jest na wierzchu. Enter czeka, aż zostaną puszczone Enter, Alt, Ctrl, Shift i klawisze Windows, aby nie wywołać skrótu.

Launcher, który tworzy z gry własny program Windows, może sam przejść ten ekran, zanim którykolwiek gracz ma pada, a gra może wtedy zgłosić, że kontroler jest odłączony. DLL wyłącza to przy wczytaniu (`src/main.cpp`), więc ekran przechodzi tylko ta funkcja. Razem z tym wyłącza się szybsze pierwsze wczytywanie tego launchera.

Podpowiedzi samej gry podążają za urządzeniem znalezionym przez `shared/devices.cpp`: `shared/input.cpp` zapisuje je jako klawiaturę, Xbox lub PlayStation do bajtu, w którym launcher trzyma ostatni rodzaj wejścia (`shared/lastinput.cpp`, znajdowany w czasie działania po wzorcu kodu). Jeśli bajt nie zostanie znaleziony, log to powie.
