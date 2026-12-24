# Como contribuir

[English](../../../CONTRIBUTING.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Obrigado por ajudar. O Vice Patch é uma única DLL com correções e pequenos acréscimos para o jogo. Cada correção fica na sua própria pasta, então uma contribuição costuma ser uma pasta e uma linha em uma lista.

## Achou algo errado no jogo?

Você não precisa escrever código. Se o jogo se comporta mal e o patch poderia corrigir, [abra uma issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) com o formulário "Fix or feature suggestion". Diga em que parte do jogo acontece, o que você vê e o que esperava. Um vídeo ou uma captura de tela ajuda, e o `VicePatch.log` também, se o patch estiver envolvido.

## Tem uma correção?

Mande um pull request. Uma correção nova é uma pasta em `src/features/<name>/` com um `README.md`, mais uma linha em `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) mostra como o código está organizado, e os passos abaixo cobrem o resto. Se não tiver certeza de que a ideia se encaixa, abra uma issue antes e pergunte.

## Onde cada mudança fica

- **Uma correção ou pequeno acréscimo para o jogo:** aqui, como uma pasta de feature em `src/features/`.
- **Traduções da linha de saída:** aqui, em `src/features/exit-game/strings.cpp`. Só português (Brasil) e inglês foram conferidos com o texto do próprio jogo, então a correção de um falante nativo que jogue nesse idioma é bem-vinda.

## Antes de começar

1. Veja as [issues abertas](https://github.com/HexAbyss/vice-patch/issues). Se a sua ideia não estiver lá, abra uma e diga o que pretende fazer.
2. Trabalhe em uma branch chamada `feat/...` ou `fix/...`. Não faça commit na `main`.
3. Mantenha o pull request pequeno e sobre uma coisa só.

## O que toda mudança deve respeitar

- Somente offline. Nada aqui pode mexer com o jogo online.
- Uma DLL, sem instalador, sem arquivos extras para o usuário. A instalação continua sendo "copiar um arquivo para `mods`".
- Nada de arquivos do jogo, chaves ou assets extraídos no repositório. Capturas de tela do patch funcionando podem.
- Uma feature tem a própria pasta com um `README.md`. O código que uma segunda feature precisar vai para `src/shared/`; até lá, fica na feature.
- Escreva o código, a documentação e as mensagens de commit em inglês.

## Compilando

Você precisa do Visual Studio ou das Build Tools com "Desktop development with C++". Na pasta do repositório:

```
build.bat
```

Ele gera `build\dist\VicePatch.dll`. Copie-a para a pasta `mods` com o jogo fechado e teste sua mudança no jogo. [docs/DEVELOPING.md](DEVELOPING.md) explica a organização do código.

## Abrindo o pull request

- Diga o que mudou e por quê, e como você testou. Se não rodou no jogo, diga isso.
- Vincule a issue que ele fecha com `Closes #N`.
- Preencha o modelo de pull request.

Um mantenedor revisa e faz o merge. Por favor, não faça o merge do seu próprio pull request.

## Testando

Um bom relato de teste é tão útil quanto um patch. Diga qual versão do jogo e do launcher você usou, o que fez e o que viu, e anexe o `VicePatch.log` (e o `VicePatch.previous.log`, quando a execução em questão foi a anterior).

Ao contribuir, você concorda que seu trabalho seja publicado sob a [licença MIT](../../../LICENSE) e que seguirá o [Código de Conduta](CODE_OF_CONDUCT.md).
