# Vice Patch

Correções e pequenos acréscimos em uma única DLL. Pense nele como um patch não oficial: cada correção fica na sua própria pasta e pode ser lida separadamente.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## Instalação

1. Baixe o [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extraia na pasta `mods` (no launcher: **Mods > Open folder**). O zip traz a `VicePatch.dll` e a licença na raiz, então extraia direto em `mods`.
3. Inicie o jogo.

Sem instalador, sem prompt de comando, sem pasta extra. Para remover, apague a `VicePatch.dll`.

As próximas versões podem se atualizar sozinhas: a DLL procura uma versão nova quando o jogo inicia e, depois que o jogo carrega, mostra uma página em tela cheia que pergunta antes de instalar qualquer coisa. Para desligar isso, desative "Verificar ao iniciar" em Atualizações, na página Mods do menu de pausa; depois disso nenhuma requisição é feita. Os detalhes estão em [docs/UPDATING.md](UPDATING.md).

## O que ele faz

- **Sair do jogo:** uma linha "Sair do jogo" no fim do menu de pausa, no idioma do jogo, que abre a tela do próprio jogo para salvar e sair, cancelar ou sair sem salvar (segurando). Quando o launcher informa a pasta de dados dele, "Salvar e sair" confere se há um autosave novo ali antes de fechar.
- **Página Mods:** uma linha "Mods" acima de "Sair do jogo" abre a própria tela de Configurações do jogo com uma aba do Vice Patch, que desliga os filtros de tela do jogo e tem a chave da verificação de atualizações.
- **Filtros de tela:** a vinheta escura, o tom amarelo-esverdeado, a granulação, os efeitos de lente e a miragem de calor, cada um reduzido ou desligado na página Mods.
- **Pular a tela inicial:** passa sozinho pela tela de título escura. Em launchers nativos com o TrueKeys carregado, a alternativa pelo teclado aperta Enter para aceitar o perfil. Um controle utilizável continua tendo prioridade.
- **Cursor com controle:** quando você joga com um controle, o ponteiro do mouse não aparece mais no jogo. Ele volta no primeiro toque no teclado ou no mouse.
- **Vibração:** com um controle, as telas do próprio mod respondem a cada movimento e escolha com um pulso curto.
- **Atualizações:** uma página em tela cheia avisa dentro do jogo quando sai uma versão nova e a instala se você aceitar. Ela tem o próprio seletor de idioma.

[docs/FEATURES.md](FEATURES.md) descreve cada um.

O Vice Patch confere se a linha Configurações do menu de pausa está lá antes de adicionar Mods e Sair do jogo. Assim, as descrições e os contadores de itens das lojas não aparecem mais de uma vez quando é o próprio Vice Patch que adiciona as linhas.

O Vice Patch funciona com controles Xbox e PlayStation (DualSense), além do teclado e do mouse. Um controle PlayStation não precisa da Steam para navegar pelas linhas Mods e Sair do jogo: o Vice Patch lê o controle a partir do que o próprio jogo lê. O mesmo vale para um launcher que monta o próprio programa de Windows a partir do jogo. Esse launcher também pode passar a tela de título sozinho ou acrescentar a própria linha de saída. O Vice Patch desliga as duas coisas ao ser carregado, para que cada uma aconteça uma vez só. O primeiro carregamento mais rápido do launcher é desligado junto com a primeira.

## Logs

A DLL grava o `VicePatch.log` ao lado dela e guarda o da execução anterior como `VicePatch.previous.log`. Eles informam a versão e o idioma encontrados, o estado do menu de pausa e, nas linhas que começam com `diagnostic:`, a versão do Windows, os arquivos da pasta mods (nomes e tamanhos) e quantos outros módulos estão carregados no processo do jogo, com quantos deles são de um tipo conhecido por fazer hook em jogos. Nenhum nome de pasta, nome de programa ou outro dado pessoal é gravado, e nada sai do seu computador. Anexe os logs ao relatar um problema e diga quais outros mods você usa. Se o jogo travar ou algo parecer errado, tente uma vez só com a `VicePatch.dll` na pasta `mods`. Se funcionar, devolva os outros mods um de cada vez até achar o que não se dá bem com ele e diga qual é. Os passos estão em [SUPPORT.md](SUPPORT.md).

## Compilação

Visual Studio ou as Build Tools com "Desktop development with C++" e depois `build.bat`. A DLL sai em `build\dist\VicePatch.dll`. O código é explicado em [docs/DEVELOPING.md](DEVELOPING.md).

Autores de mods que queiram adicionar uma linha ao menu de pausa podem seguir [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md), para que as linhas de mods diferentes funcionem juntas.

## Como contribuir

Achou algo errado no jogo? Abra uma issue. Sabe como corrigir? Envie um pull request. Os dois são bem-vindos, e [CONTRIBUTING.md](CONTRIBUTING.md) explica como. Veja também [SUPPORT.md](SUPPORT.md) e [SECURITY.md](SECURITY.md). Todos que participam seguem o [Código de Conduta](CODE_OF_CONDUCT.md).

## Licença

MIT, veja [LICENSE](../../../LICENSE).
