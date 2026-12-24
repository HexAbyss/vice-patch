# Vice Patch

Correções e pequenos acréscimos em uma única DLL. Pense nele como um patch não oficial: cada correção fica na sua própria pasta e pode ser lida separadamente.

![Vice Patch](../../art/vice-patch-banner.png)

[English](../../README.md) · **Português (Brasil)** · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

## Instalação

1. Baixe o [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extraia na pasta `mods` (no launcher: **Mods > Open folder**). O zip traz a `VicePatch.dll` e a licença na raiz, então extraia direto em `mods`.
3. Inicie o jogo.

Sem instalador, sem prompt de comando, sem pasta extra. Para remover, apague a `VicePatch.dll`.

As próximas versões podem se atualizar sozinhas: a DLL procura uma versão nova quando o jogo inicia e, depois que o jogo carrega, mostra uma página em tela cheia que pergunta antes de instalar qualquer coisa. Para desligar isso, desative "Verificar ao iniciar" em Atualizações, na página Mods do menu de pausa; depois disso nenhuma requisição é feita. Os detalhes estão em [docs/UPDATING.md](../UPDATING.md).

## O que ele faz

- **Sair do jogo:** uma linha "Sair do jogo" no fim do menu de pausa, no idioma do jogo, com uma pergunta de confirmação.
- **Página Mods:** uma linha "Mods" acima de "Sair do jogo" abre uma página parecida com a de Configurações do próprio jogo, com uma aba para cada mod. A aba do Vice Patch desliga os filtros de tela do jogo e tem a chave da verificação de atualizações.
- **Filtros de tela:** a vinheta escura, o tom amarelo-esverdeado, a granulação, os efeitos de lente e a miragem de calor, cada um reduzido ou desligado na página Mods.
- **Pular a tela inicial:** passa sozinho pela tela de título escura.
- **Cursor com controle:** quando você joga com um controle, o ponteiro do mouse não aparece mais no jogo. Ele volta no primeiro toque no teclado ou no mouse.
- **Atualizações:** uma página em tela cheia avisa dentro do jogo quando sai uma versão nova e a instala se você aceitar. Ela tem o próprio seletor de idioma.

[docs/FEATURES.md](../FEATURES.md) descreve cada um.

O Vice Patch funciona com controles Xbox e PlayStation (DualSense), além do teclado e do mouse. Um controle PlayStation não precisa da Steam para navegar pelas linhas Mods e Sair do jogo: o Vice Patch lê o controle a partir do que o próprio jogo lê.

## Logs

A DLL grava o `VicePatch.log` ao lado dela e guarda o da execução anterior como `VicePatch.previous.log`. Eles informam a versão e o idioma encontrados, o estado do menu de pausa e, nas linhas que começam com `diagnostic:`, a versão do Windows, os arquivos da pasta mods (nomes e tamanhos) e quantos outros módulos estão carregados no processo do jogo, com quantos deles são de um tipo conhecido por fazer hook em jogos. Nenhum nome de pasta, nome de programa ou outro dado pessoal é gravado, e nada sai do seu computador. Anexe os logs ao relatar um problema e diga quais outros mods você usa. Se o jogo travar ou algo parecer errado, tente uma vez só com a `VicePatch.dll` na pasta `mods`. Se funcionar, devolva os outros mods um de cada vez até achar o que não se dá bem com ele e diga qual é. Os passos estão em [SUPPORT.md](../../SUPPORT.md).

## Compilação

Visual Studio ou as Build Tools com "Desktop development with C++" e depois `build.bat`. A DLL sai em `build\dist\VicePatch.dll`. O código é explicado em [docs/DEVELOPING.md](../DEVELOPING.md).

Autores de mods que queiram adicionar uma linha ao menu de pausa podem seguir [docs/PAUSE-MENU-ROWS.md](../PAUSE-MENU-ROWS.md), para que as linhas de mods diferentes funcionem juntas.

## Como contribuir

Achou algo errado no jogo? Abra uma issue. Sabe como corrigir? Envie um pull request. Os dois são bem-vindos, e [CONTRIBUTING.md](../../CONTRIBUTING.md) explica como. Veja também [SUPPORT.md](../../SUPPORT.md) e [SECURITY.md](../../SECURITY.md). Todos que participam seguem o [Código de Conduta](../../CODE_OF_CONDUCT.md).

## Licença

MIT, veja [LICENSE](../../LICENSE).
