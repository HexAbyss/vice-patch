# Segurança

[English](../../../SECURITY.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

O Vice Patch é uma DLL que roda dentro do processo do jogo, então uma falha nele pode ter consequências. Por favor, relate-a em privado.

## Como relatar

Use **Security > Report a vulnerability** na página do repositório no GitHub. Não abra uma issue pública para isso. Diga o que encontrou, como reproduzir e qual versão usou.

Um mantenedor vai responder assim que puder e dirá o que está planejado. Este é um projeto pequeno, então não há prazo fixo de resposta.

## O que está no escopo

- O código deste repositório (`src/` e o script de build).
- O que a DLL faz com o processo do jogo: a memória que lê e escreve, a entrada que injeta e a janela que desenha.

## Como se proteger como usuário

- Baixe apenas dos releases deste repositório ou compile você mesmo.
- Instale somente outros mods em que você confia. Eles rodam dentro do jogo, como este.
- O patch é apenas para jogo offline.
