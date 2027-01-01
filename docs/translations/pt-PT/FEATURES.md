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
| [Vibração](#vibração) | o comando responde ao que faz nos ecrãs do Vice Patch |

O mod lê o idioma definido no jogo, por isso a linha Sair do jogo e o respetivo ecrã de saída seguem esse idioma. Quando essa definição não pode ser lida, o idioma é reconhecido pelas palavras do menu de pausa.

## Sair do jogo

O menu de pausa não tem forma de sair do jogo. Isto acrescenta uma linha no fim da lista, depois de Mods.

- Selecione-a descendo a partir de Mods ou subindo a partir do Mapa, com o direcional, o manípulo ou as setas. Um clique também funciona.
- O realce do próprio jogo sai da linha onde estava, por isso só uma linha parece selecionada.
- Confirmar abre o alerta em ecrã inteiro do próprio jogo, com "Salvar e sair", "Cancelar" e "Sair sem salvar". A última opção tem de ser mantida premida, por isso um toque não faz nada. Cancelar volta ao menu de pausa, e sair fecha a janela do jogo como o botão de fechar.
- "Salvar e sair" só fecha o jogo depois de a nova gravação ser verificada no disco; onde não é encontrada nenhuma pasta de gravações, depois de o jogo acabar de guardar. Se a gravação não for confirmada, o jogo continua aberto e o ecrã oferece tentar de novo, cancelar ou sair sem guardar.
- Quando o ecrã do jogo não pode ser usado, o Vice Patch desenha a sua própria pergunta de sim e não. Os comandos dela mostram as letras da Xbox, os símbolos da PlayStation ou as teclas, conforme o que usou em último lugar, e enquanto está aberta o jogo não recebe entrada.

Detalhes: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.pt-PT.md).

## Saltar a abertura

O jogo abre num ecrã escuro e espera por um botão. O patch sabe pela memória do jogo que essa abertura está no ecrã e carrega no botão por si, primeiro pelo comando e com uma tecla como alternativa: Shift, ou Enter em launchers nativos com o TrueKeys. Depois disso, o jogo mostra os comandos do dispositivo que tem (comando PlayStation ou Xbox).

Detalhes: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.pt-PT.md).

## Cursor com comando

O ponteiro do rato fica no ecrã enquanto joga com um comando. É escondido à primeira entrada do comando e regressa à primeira entrada de teclado ou rato. No ecrã de título também fica escondido, seja qual for o dispositivo.

Detalhes: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.pt-PT.md).

## Página Mods

Uma linha "Mods" fica por cima de "Sair do jogo" no fim do menu de pausa. Confirmá-la (ou clicar) abre o próprio ecrã de Configurações do jogo com um único separador, Vice Patch: os filtros de ecrã e, por baixo, "Verificar ao iniciar" (Atualizações).

- O jogo desenha e controla este ecrã como o resto das Configurações, com a nota da linha selecionada e os comandos dos botões. Os textos estão no idioma do jogo.
- O botão do jogo que repõe a predefinição repõe a linha selecionada, e o que repõe tudo repõe todas: os filtros em 10 (o do próprio jogo) e a verificação de atualizações ligada. As definições do jogo não são alteradas.
- As escolhas são guardadas na hora no `hexabyss-update.ini`, que explica cada uma em comentários, caso prefira editá-lo à mão.
- Quando o ecrã do jogo não pode ser usado (por exemplo, depois de uma atualização do jogo), o Vice Patch desenha uma página própria no mesmo estilo, com as mesmas definições. Nela, os botões superiores ou Q e E mudam de mod, o botão ou a tecla X repõe a linha na predefinição, e Voltar fecha a página.

Detalhes: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.pt-PT.md).

## Filtros de ecrã

O jogo coloca uma vinheta escura nas margens e no topo do ecrã, um tom quente amarelo-esverdeado sobre a imagem e, em alguns efeitos, grão, franjas e distorção de lente e miragem de calor sobre o chão quente. Cada um tem um controlo deslizante no separador do Vice Patch na página Mods: 0 retira-o, 10 mantém o do jogo (a predefinição). A escolha é memorizada.

Detalhes: [src/features/filters/README.md](../../../src/features/filters/docs/README.pt-PT.md).

## Vibração

Quando joga com um comando, os ecrãs do próprio Vice Patch respondem com um impulso curto dos motores.

- Página Mods, quando é o mod que a desenha: um impulso ao abrir, a cada movimento entre as linhas, a cada mudança de valor e ao voltar. L1 (LB) sente-se no lado esquerdo do comando e R1 (RB) no direito.
- Sair do jogo: um impulso quando o ecrã de saída abre e em cada escolha, e outro se a gravação não for confirmada.
- Página de atualização: um impulso duplo quando aparece, um impulso a cada escolha, e um no fim que diz se a atualização correu bem.
- O teclado e o rato nunca fazem o comando vibrar, e não há opção para desligar a vibração.
- Feito para comandos Xbox, DualSense, DualSense Edge e DualShock 4, por USB ou Bluetooth. Até agora foi experimentado num DualSense por USB.

Detalhes: [DEVELOPING.md](DEVELOPING.md).
