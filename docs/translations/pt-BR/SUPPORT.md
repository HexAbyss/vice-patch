# Suporte

[English](../../../SUPPORT.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Algo não funciona

1. Confira se o `VicePatch.dll` está na pasta `mods` (no launcher: **Mods > Open folder**) e se você iniciou o jogo depois de copiá-lo.
2. No launcher, veja **Mods** e **Console**. O mod deve aparecer como carregado.
3. Abra o `VicePatch.log`, ao lado da DLL. Ele diz qual versão do jogo encontrou e em que estado estava o menu de pausa. Se a versão não for reconhecida, a DLL não faz nada, de propósito.
4. Feche o jogo antes de substituir a DLL. O Windows mantém o arquivo bloqueado enquanto o jogo roda.
5. Se o jogo travar, não iniciar ou algo parecer errado, tente uma vez só com o Vice Patch: tire todos os outros mods da pasta `mods` (mova-os para outro lugar), deixe o `VicePatch.dll` e inicie o jogo. Se funcionar, devolva os outros mods um de cada vez, iniciando o jogo a cada vez, até o problema voltar. O último que você adicionou é o que não se dá bem com o Vice Patch.

## Ainda não resolveu

Abra um [relato de bug](https://github.com/HexAbyss/vice-patch/issues/new/choose) e anexe o `VicePatch.log`, a versão do seu launcher e a versão do Vice Patch. Diga quais outros mods você usa e se o problema continua só com o Vice Patch na pasta `mods` (passo 5 acima). Se descobriu com qual mod ele não se dá bem, diga o nome: é o que permite corrigir para todo mundo.

## Outras perguntas

Perguntas sobre o que este patch corrige ou como ele é compilado vão para as [issues](https://github.com/HexAbyss/vice-patch/issues).
