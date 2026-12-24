# Segurança

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · **Português (Portugal)** · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

O Vice Patch é uma DLL que corre dentro do processo do jogo, por isso uma falha nele pode ter consequências. Por favor, comunique-a em privado.

## Como comunicar

Use **Security > Report a vulnerability** na página do repositório no GitHub. Não abra uma issue pública para isto. Diga o que encontrou, como reproduzir e que versão usou.

Um responsável responde assim que puder e dirá o que está planeado. É um projeto pequeno, por isso não há um prazo fixo de resposta.

## O que está no âmbito

- O código deste repositório (`src/` e o script de compilação).
- O que a DLL faz ao processo do jogo: a memória que lê e escreve, a entrada que injeta e a janela que desenha.

## Proteger-se como utilizador

- Transfira apenas dos releases deste repositório ou compile-o você mesmo.
- Instale apenas outros mods em que confie. Correm dentro do jogo, como este.
- O patch destina-se apenas ao jogo offline.
