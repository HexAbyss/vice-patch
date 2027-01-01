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
| [Vibração](#vibração) | o controle responde ao que você faz nas telas do Vice Patch |

O mod lê o idioma configurado no jogo, então a linha Sair do jogo e a tela de saída dela seguem esse idioma. Quando essa configuração não pode ser lida, o idioma é reconhecido pelas palavras do menu de pausa.

## Sair do jogo

O menu de pausa não tem como sair do jogo. Este recurso adiciona uma linha no fim da lista, depois de Mods.

- Selecione-a descendo a partir de Mods ou subindo a partir de Mapa, com o direcional, o analógico ou as setas. Um clique também funciona.
- O destaque do próprio jogo sai da linha onde estava, então só uma linha parece selecionada.
- Confirmar abre o alerta em tela cheia do próprio jogo, com "Salvar e sair", "Cancelar" e "Sair sem salvar". A última opção precisa ser segurada, então um toque não faz nada. Cancelar volta ao menu de pausa, e sair fecha a janela do jogo como o botão de fechar.
- "Salvar e sair" só fecha o jogo depois que o novo save é conferido no disco; onde nenhuma pasta de saves é encontrada, depois que o jogo termina de salvar. Se o salvamento não for confirmado, o jogo continua aberto e a tela oferece tentar de novo, cancelar ou sair sem salvar.
- Quando a tela do jogo não pode ser usada, o Vice Patch desenha a própria pergunta de sim e não. Os comandos dela mostram as letras do Xbox, os símbolos do PlayStation ou as teclas, conforme o que você usou por último, e enquanto ela está aberta o jogo não recebe entrada.

Detalhes: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.pt-BR.md).

## Pular a abertura

O jogo abre em uma tela escura e espera um botão. O patch sabe pela memória do jogo que essa abertura está na tela e aperta o botão por você, primeiro pelo controle e com uma tecla como alternativa: Shift, ou Enter em launchers nativos com o TrueKeys. Depois disso, o jogo mostra os comandos do dispositivo que você tem (controle de PlayStation ou Xbox).

Detalhes: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.pt-BR.md).

## Cursor com controle

O ponteiro do mouse fica na tela enquanto você joga com um controle. Ele é escondido na primeira entrada do controle e volta na primeira entrada de teclado ou mouse. Na tela de título ele também fica escondido, seja qual for o dispositivo.

Detalhes: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.pt-BR.md).

## Página Mods

Uma linha "Mods" fica acima de "Sair do jogo" no fim do menu de pausa. Confirmar (ou clicar) abre a própria tela de Configurações do jogo com uma única aba, Vice Patch: os filtros de tela e, abaixo deles, "Verificar ao iniciar" (Atualizações).

- O jogo desenha e controla essa tela como o resto das Configurações, com a nota da linha selecionada e os comandos dos botões. Os textos estão no idioma do jogo.
- O botão do jogo que restaura o padrão volta a linha selecionada, e o que restaura tudo volta todas: os filtros em 10 (o do próprio jogo) e a verificação de atualizações ligada. As configurações do jogo não são alteradas.
- As escolhas são salvas na hora no `hexabyss-update.ini`, que explica cada uma em comentários caso você prefira editar à mão.
- Quando a tela do jogo não pode ser usada (por exemplo, depois de uma atualização do jogo), o Vice Patch desenha uma página própria no mesmo estilo, com as mesmas configurações. Nela, os botões superiores ou Q e E mudam de mod, o botão ou a tecla X volta a linha ao padrão, e Voltar fecha a página.

Detalhes: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.pt-BR.md).

## Filtros de tela

O jogo coloca uma vinheta escura nas bordas e no topo da tela, um tom quente amarelo-esverdeado sobre a imagem e, em alguns efeitos, granulação, franjas e distorção de lente e miragem de calor sobre o chão quente. Cada um tem um controle deslizante na aba do Vice Patch na página Mods: 0 tira o filtro, 10 mantém o do jogo (o padrão). A escolha é lembrada.

Detalhes: [src/features/filters/README.md](../../../src/features/filters/docs/README.pt-BR.md).

## Vibração

Quando você joga com um controle, as telas do próprio Vice Patch respondem com um pulso curto dos motores.

- Página Mods, quando é o mod que a desenha: um pulso ao abrir, a cada movimento entre as linhas, a cada mudança de valor e ao voltar. L1 (LB) é sentido no lado esquerdo do controle e R1 (RB) no direito.
- Sair do jogo: um pulso quando a tela de saída abre e a cada escolha, e outro se o salvamento não for confirmado.
- Página de atualização: um pulso duplo quando ela aparece, um pulso a cada escolha, e um no fim que diz se a atualização deu certo.
- Teclado e mouse nunca fazem o controle vibrar, e não há opção para desligar a vibração.
- Feito para controles Xbox, DualSense, DualSense Edge e DualShock 4, por USB ou Bluetooth. Até agora foi testado em um DualSense por USB.

Detalhes: [DEVELOPING.md](DEVELOPING.md).
