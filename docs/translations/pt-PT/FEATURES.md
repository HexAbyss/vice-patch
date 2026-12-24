# Funcionalidades

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · **Português (Portugal)** · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Tudo o que o Vice Patch faz, uma secção por funcionalidade. Cada uma tem também um README na sua pasta em `src/features/` com os detalhes de como funciona.

| Funcionalidade | O que faz |
|---|---|
| [Sair do jogo](#sair-do-jogo) | uma linha "Sair do jogo" no fim do menu de pausa |
| [Página Mods](#página-mods) | uma linha "Mods" por cima de Sair e uma página com as definições de cada mod |
| [Filtros de ecrã](#filtros-de-ecrã) | retira a vinheta, o tom de cor, o grão, os efeitos de lente e a miragem de calor do jogo |
| [Saltar a abertura](#saltar-a-abertura) | passa sozinho o ecrã de título escuro |
| [Cursor com comando](#cursor-com-comando) | esconde o ponteiro do rato enquanto um comando está em uso |

O idioma do jogo é lido do texto do seu próprio menu de pausa, por isso a linha Sair do jogo e a respetiva pergunta seguem o idioma definido no jogo.

## Sair do jogo

O menu de pausa não tem forma de sair do jogo. Isto acrescenta uma linha no fim da lista, depois de Mods.

- Selecione-a descendo a partir de Mods ou subindo a partir do Mapa, com o direcional, o manípulo ou as setas. Um clique também funciona.
- O realce do próprio jogo sai da linha onde estava, por isso só uma linha parece selecionada.
- Confirmar abre uma pergunta ao estilo das perguntas de guardar e carregar do jogo. Sim fecha a janela do jogo como o botão de fechar; Não volta ao menu.
- Os comandos no ecrã mostram as letras da Xbox, os símbolos da PlayStation ou as teclas, conforme o que usou em último lugar.
- Enquanto a pergunta está aberta o jogo não recebe entrada, por isso responder não carrega também num botão do menu.

Detalhes: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.pt-PT.md).

## Saltar a abertura

O jogo abre num ecrã escuro e espera por um botão. O patch sabe pela memória do jogo que essa abertura está no ecrã e carrega no botão por si, primeiro pelo comando e com Shift como alternativa. Depois disso, o jogo mostra os comandos do dispositivo que tem (comando PlayStation ou Xbox).

Detalhes: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.pt-PT.md).

## Cursor com comando

O ponteiro do rato fica no ecrã enquanto joga com um comando. É escondido à primeira entrada do comando e regressa à primeira entrada de teclado ou rato. No ecrã de título também fica escondido, seja qual for o dispositivo.

Detalhes: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.pt-PT.md).

## Página Mods

Uma linha "Mods" fica por cima de "Sair do jogo" no fim do menu de pausa. Confirmá-la (ou clicar) abre uma página feita como a página de Configurações do jogo: os mods são os separadores no topo, as definições do mod selecionado são as linhas à esquerda e uma nota sobre a linha selecionada fica à direita.

- Cima e baixo movem entre as linhas, esquerda e direita mudam um valor (mantendo premido, repetem), os botões superiores ou Q e E mudam de mod, o botão ou a tecla X repõe a linha na predefinição, e Voltar fecha a página.
- Tudo é também clicável. A página tem controlos deslizantes, interruptores, escolhas e botões de opção, ao estilo do jogo.
- O separador do Vice Patch tem os filtros de ecrã e, por baixo, "Verificar ao iniciar" (Atualizações). As escolhas ficam no `hexabyss-update.ini`, que explica cada uma em comentários, caso prefira editá-lo à mão.
- A página está no idioma do jogo e tapa o menu de pausa enquanto está aberta; o jogo não recebe entrada entretanto.

Detalhes: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.pt-PT.md).

## Filtros de ecrã

O jogo coloca uma vinheta escura nas margens e no topo do ecrã, um tom quente amarelo-esverdeado sobre a imagem e, em alguns efeitos, grão, franjas e distorção de lente e miragem de calor sobre o chão quente. Cada um tem um controlo deslizante no separador do Vice Patch na página Mods: 0 retira-o, 10 mantém o do jogo (a predefinição). A escolha é memorizada.

Detalhes: [src/features/filters/README.md](../../../src/features/filters/docs/README.pt-PT.md).
