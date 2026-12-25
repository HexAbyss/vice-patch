# Suporte

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · **Português (Portugal)** · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Alguma coisa não funciona

1. Confirme que o `VicePatch.dll` está na pasta `mods` (no launcher: **Mods > Open folder**) e que iniciou o jogo depois de o copiar.
2. No launcher, veja **Mods** e **Console**. O mod deve aparecer como carregado.
3. Abra o `VicePatch.log`, junto à DLL. Indica que versão do jogo encontrou e em que estado estava o menu de pausa. Se a versão não for reconhecida, a DLL não faz nada, de propósito.
4. Feche o jogo antes de substituir a DLL. O Windows mantém o ficheiro bloqueado enquanto o jogo corre.
5. Se o jogo bloquear, não arrancar ou algo parecer errado, experimente uma vez só com o Vice Patch: retire todos os outros mods da pasta `mods` (mova-os para outro sítio), deixe o `VicePatch.dll` e inicie o jogo. Se funcionar, volte a colocar os outros mods um a um, iniciando o jogo de cada vez, até o problema regressar. O último que acrescentou é o que não se dá bem com o Vice Patch.

## Continua sem solução

Abra um [relatório de erro](https://github.com/HexAbyss/vice-patch/issues/new/choose) e anexe o `VicePatch.log`, a versão do seu launcher e a versão do Vice Patch. Diga que outros mods usa e se o problema se mantém só com o Vice Patch na pasta `mods` (passo 5 acima). Se descobriu com que mod ele não se dá bem, indique o nome: é o que permite corrigi-lo para toda a gente.

## Outras perguntas

As perguntas sobre o que este patch corrige ou como é compilado vão para as [issues](https://github.com/HexAbyss/vice-patch/issues).
