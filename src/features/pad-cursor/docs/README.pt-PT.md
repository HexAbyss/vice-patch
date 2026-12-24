# pad-cursor

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · **Português (Portugal)** · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

O ponteiro do rato fica no ecrã enquanto um comando está em uso. Esta feature esconde-o à primeira entrada do comando e volta a mostrá-lo à primeira entrada de teclado ou rato, tal como o jogo já alterna os comandos no ecrã entre comando e teclado.

- O dispositivo vem de `shared/devices.cpp`, que observa a entrada real diretamente: o teclado e o rato através de hooks de baixo nível (a entrada injetada por outro programa, como o rato que o launcher cria a partir do manípulo no mapa, não conta), e os comandos através de XInput e Windows.Gaming.Input. O ponteiro fica escondido enquanto a última entrada real for de um comando e visível enquanto for do teclado ou do rato (`shared/input.cpp`).
- Outras features podem forçar o ponteiro escondido com `input::hidePointer` (o skip-start fá-lo no ecrã de título).
- O ponteiro é definido como nenhum por um hook na thread da janela do jogo, depois de cada `WM_SETCURSOR` (`pad_cursor.cpp`).
