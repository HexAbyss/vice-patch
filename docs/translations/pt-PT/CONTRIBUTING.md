# Como contribuir

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · **Português (Portugal)** · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Obrigado pela ajuda. O Vice Patch é uma única DLL com correções e pequenos acréscimos para o jogo. Cada correção fica na sua própria pasta, por isso uma contribuição costuma ser uma pasta e uma linha numa lista.

## Encontrou algo errado no jogo?

Não precisa de escrever código. Se o jogo se porta mal e o patch o poderia corrigir, [abra uma issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) com o formulário "Fix or feature suggestion". Diga em que parte do jogo acontece, o que vê e o que esperava. Um vídeo ou uma captura de ecrã ajuda, e o `VicePatch.log` também, se o patch estiver envolvido.

## Tem uma correção?

Envie um pull request. Uma correção nova é uma pasta em `src/features/<name>/` com um `README.md`, mais uma linha em `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) mostra como o código está organizado, e os passos abaixo tratam do resto. Se não tiver a certeza de que a ideia se enquadra, abra primeiro uma issue e pergunte.

## Onde fica cada alteração

- **Uma correção ou pequeno acréscimo para o jogo:** aqui, como uma pasta de feature em `src/features/`.
- **Traduções da linha de saída:** aqui, em `src/features/exit-game/strings.cpp`. Só o português (Brasil) e o inglês foram confirmados com o texto do próprio jogo, por isso é bem-vinda a correção de um falante nativo que jogue nesse idioma.

## Antes de começar

1. Veja as [issues abertas](https://github.com/HexAbyss/vice-patch/issues). Se a sua ideia não estiver lá, abra uma e diga o que pretende fazer.
2. Trabalhe num branch chamado `feat/...` ou `fix/...`. Não faça commit na `main`.
3. Mantenha o pull request pequeno e sobre uma só coisa.

## O que qualquer alteração deve respeitar

- Apenas offline. Nada aqui pode mexer no jogo online.
- Uma DLL, sem instalador, sem ficheiros extra para o utilizador. A instalação continua a ser "copiar um ficheiro para `mods`".
- Nada de ficheiros do jogo, chaves ou recursos extraídos no repositório. Capturas de ecrã do patch a funcionar são aceites.
- Uma feature tem a sua própria pasta com um `README.md`. O código de que uma segunda feature precise passa para `src/shared/`; até lá, fica na feature.
- Escreva o código, a documentação e as mensagens de commit em inglês.

## Compilar

Precisa do Visual Studio ou das Build Tools com "Desktop development with C++". Na pasta do repositório:

```
build.bat
```

Cria `build\dist\VicePatch.dll`. Copie-a para a pasta `mods` com o jogo fechado e experimente a sua alteração no jogo. [docs/DEVELOPING.md](DEVELOPING.md) explica a organização do código.

## Abrir o pull request

- Diga o que mudou e porquê, e como o experimentou. Se não o correu no jogo, diga-o.
- Associe a issue que ele fecha com `Closes #N`.
- Preencha o modelo de pull request.

Um responsável revê e faz o merge. Por favor, não faça o merge do seu próprio pull request.

## Testar

Um bom relatório de teste é tão útil como um patch. Diga que versão do jogo e do launcher usou, o que fez e o que viu, e anexe o `VicePatch.log` (e o `VicePatch.previous.log`, quando a execução em causa foi a anterior).

Ao contribuir, aceita que o seu trabalho seja publicado sob a [licença MIT](../../../LICENSE) e que segue o [Código de Conduta](CODE_OF_CONDUCT.md).
