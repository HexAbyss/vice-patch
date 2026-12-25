# Recursos

[English](../../FEATURES.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Tudo o que o Vice Patch faz, uma seção por recurso. Cada recurso também tem um README na sua pasta em `src/features/` com os detalhes de como funciona.

| Recurso | O que faz |
|---|---|
| [Sair do jogo](#sair-do-jogo) | uma linha "Sair do jogo" no fim do menu de pausa |
| [Página Mods](#página-mods) | uma linha "Mods" acima de Sair e uma página com as configurações de cada mod |
| [Filtros de tela](#filtros-de-tela) | tira a vinheta, o tom de cor, a granulação, os efeitos de lente e a miragem de calor do jogo |
| [Pular a abertura](#pular-a-abertura) | passa sozinho pela tela de título escura |
| [Cursor com controle](#cursor-com-controle) | esconde o ponteiro do mouse enquanto um controle está em uso |

O idioma do jogo é lido do texto do próprio menu de pausa, então a linha Sair do jogo e a pergunta dela seguem o idioma definido no jogo.

## Sair do jogo

O menu de pausa não tem como sair do jogo. Este recurso adiciona uma linha no fim da lista, depois de Mods.

- Selecione-a descendo a partir de Mods ou subindo a partir de Mapa, com o direcional, o analógico ou as setas. Um clique também funciona.
- O destaque do próprio jogo sai da linha onde estava, então só uma linha parece selecionada.
- Confirmar abre uma pergunta no estilo das perguntas de salvar e carregar do jogo. Sim fecha a janela do jogo como o botão de fechar; Não volta ao menu.
- Os comandos mostram as letras do Xbox, os símbolos do PlayStation ou as teclas, conforme o que você usou por último.
- Enquanto a pergunta está aberta o jogo não recebe entrada, então responder não aperta também um botão no menu.

Detalhes: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.pt-BR.md).

## Pular a abertura

O jogo abre em uma tela escura e espera um botão. O patch sabe pela memória do jogo que essa abertura está na tela e aperta o botão por você, primeiro pelo controle e com Shift como alternativa. Depois disso, o jogo mostra os comandos do dispositivo que você tem (controle de PlayStation ou Xbox).

Detalhes: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.pt-BR.md).

## Cursor com controle

O ponteiro do mouse fica na tela enquanto você joga com um controle. Ele é escondido na primeira entrada do controle e volta na primeira entrada de teclado ou mouse. Na tela de título ele também fica escondido, seja qual for o dispositivo.

Detalhes: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.pt-BR.md).

## Página Mods

Uma linha "Mods" fica acima de "Sair do jogo" no fim do menu de pausa. Confirmar (ou clicar) abre uma página feita como a página de Configurações do jogo: os mods são as abas no topo, as configurações do mod selecionado são as linhas à esquerda e uma nota sobre a linha selecionada fica à direita.

- Cima e baixo movem entre as linhas, esquerda e direita mudam um valor (segurando, repetem), os botões superiores ou Q e E mudam de mod, o botão ou a tecla X volta a linha ao padrão, e Voltar fecha a página.
- Tudo também é clicável. A página tem controles deslizantes, chaves, escolhas e botões de opção, no estilo do jogo.
- A aba do Vice Patch tem os filtros de tela e, abaixo deles, "Verificar ao iniciar" (Atualizações). As escolhas ficam no `hexabyss-update.ini`, que explica cada uma em comentários caso você prefira editar à mão.
- A página está no idioma do jogo e cobre o menu de pausa enquanto está aberta; o jogo não recebe entrada nesse tempo.

Detalhes: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.pt-BR.md).

## Filtros de tela

O jogo coloca uma vinheta escura nas bordas e no topo da tela, um tom quente amarelo-esverdeado sobre a imagem e, em alguns efeitos, granulação, franjas e distorção de lente e miragem de calor sobre o chão quente. Cada um tem um controle deslizante na aba do Vice Patch na página Mods: 0 tira o filtro, 10 mantém o do jogo (o padrão). A escolha é lembrada.

Detalhes: [src/features/filters/README.md](../../../src/features/filters/docs/README.pt-BR.md).
