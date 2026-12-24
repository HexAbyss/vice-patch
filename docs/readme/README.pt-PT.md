# Vice Patch

Correções e pequenos acrescentos numa única DLL. Pense nele como um patch não oficial: cada correção está na sua própria pasta e pode ser lida em separado.

![Vice Patch](../../art/vice-patch-banner.png)

[English](../../README.md) · [Português (Brasil)](README.pt-BR.md) · **Português (Portugal)** · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

## Instalação

1. Transfira o [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extraia para a pasta `mods` (no launcher: **Mods > Open folder**). O zip traz a `VicePatch.dll` e a licença na raiz, por isso extraia diretamente para `mods`.
3. Inicie o jogo.

Sem instalador, sem linha de comandos, sem pasta adicional. Para remover, apague a `VicePatch.dll`.

As versões seguintes podem atualizar-se sozinhas: a DLL procura uma versão nova quando o jogo arranca e, depois de o jogo carregar, mostra uma página em ecrã inteiro que pergunta antes de instalar o que quer que seja. Para desativar, desligue "Verificar ao iniciar" em Atualizações, na página Mods do menu de pausa; a partir daí não é feito nenhum pedido. Os pormenores estão em [docs/UPDATING.md](../UPDATING.md).

## O que faz

- **Sair do jogo:** uma linha "Sair do jogo" no fim do menu de pausa, no idioma do jogo, com uma pergunta de confirmação.
- **Página Mods:** uma linha "Mods" acima de "Sair do jogo" abre uma página semelhante à das Configurações do próprio jogo, com um separador para cada mod. O separador do Vice Patch desliga os filtros de ecrã do jogo e tem o interruptor da verificação de atualizações.
- **Filtros de ecrã:** a vinheta escura, o tom amarelo-esverdeado, o grão, os efeitos de lente e a miragem de calor, cada um reduzido ou desligado na página Mods.
- **Saltar o ecrã inicial:** passa sozinho o ecrã de título escuro.
- **Cursor com comando:** quando joga com um comando, o ponteiro do rato deixa de aparecer no jogo. Volta ao primeiro toque no teclado ou no rato.
- **Atualizações:** uma página em ecrã inteiro avisa no jogo quando há uma versão nova e instala-a se aceitar. Tem o seu próprio seletor de idioma.

[docs/FEATURES.md](../FEATURES.md) descreve cada um.

O Vice Patch funciona com comandos Xbox e PlayStation (DualSense), além do teclado e do rato. Um comando PlayStation não precisa do Steam para percorrer as linhas Mods e Sair do jogo: o Vice Patch lê o comando a partir do que o próprio jogo lê.

## Registos

A DLL grava o `VicePatch.log` ao lado dela e guarda o da execução anterior como `VicePatch.previous.log`. Indicam a versão e o idioma encontrados, o estado do menu de pausa e, nas linhas que começam por `diagnostic:`, a versão do Windows, os ficheiros da pasta mods (nomes e tamanhos) e quantos outros módulos estão carregados no processo do jogo, com quantos deles são de um tipo conhecido por fazer hook em jogos. Não são gravados nomes de pastas, nomes de programas nem outros dados pessoais, e nada sai do seu computador. Junte os registos ao comunicar um problema e diga que outros mods usa. Se o jogo bloquear ou algo parecer errado, experimente uma vez só com a `VicePatch.dll` na pasta `mods`. Se funcionar, volte a colocar os outros mods um de cada vez até encontrar o que não se dá bem com ele e diga qual é. Os passos estão em [SUPPORT.md](../../SUPPORT.md).

## Compilação

Visual Studio ou as Build Tools com "Desktop development with C++" e depois `build.bat`. A DLL fica em `build\dist\VicePatch.dll`. O código é explicado em [docs/DEVELOPING.md](../DEVELOPING.md).

Autores de mods que queiram adicionar uma linha ao menu de pausa podem seguir [docs/PAUSE-MENU-ROWS.md](../PAUSE-MENU-ROWS.md), para que as linhas de mods diferentes funcionem em conjunto.

## Como contribuir

Encontrou algo errado no jogo? Abra uma issue. Sabe como corrigir? Envie um pull request. Ambos são bem-vindos, e [CONTRIBUTING.md](../../CONTRIBUTING.md) explica como. Veja também [SUPPORT.md](../../SUPPORT.md) e [SECURITY.md](../../SECURITY.md). Todos os participantes seguem o [Código de Conduta](../../CODE_OF_CONDUCT.md).

## Licença

MIT, veja [LICENSE](../../LICENSE).
