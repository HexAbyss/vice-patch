# pad-cursor

[English](../README.md) · **Português (Brasil)** · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

O ponteiro do mouse fica na tela enquanto um controle está em uso. Esta feature o esconde na primeira entrada do controle e o mostra de novo na primeira entrada de teclado ou mouse, do mesmo jeito que o jogo já troca os comandos na tela entre controle e teclado.

- O dispositivo vem de `shared/devices.cpp`, que observa a entrada real por conta própria: o teclado e o mouse por hooks de baixo nível (entrada injetada por outro programa, como o mouse que o launcher cria a partir do analógico no mapa, não conta), e os controles por XInput e Windows.Gaming.Input. O ponteiro fica escondido enquanto a última entrada real for de um controle e visível enquanto for do teclado ou do mouse (`shared/input.cpp`).
- Outras features podem forçar o ponteiro escondido com `input::hidePointer` (o skip-start faz isso na tela de título).
- O ponteiro é definido como nenhum por um hook na thread da janela do jogo, depois de cada `WM_SETCURSOR` (`pad_cursor.cpp`).
