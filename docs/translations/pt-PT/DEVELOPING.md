# Desenvolvimento

[English](../../DEVELOPING.md) · [Português (Brasil)](../pt-BR/DEVELOPING.md) · **Português (Portugal)** · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## Organização

```
src
├── main.cpp          o ponto de entrada da DLL e o ciclo; não conhece nenhuma feature
├── features.cpp      a lista de features, uma linha cada
├── features.h
├── shared            código usado por mais do que uma feature
│   ├── devices.cpp
│   ├── diagnostic.cpp
│   ├── extenderrows.cpp
│   ├── feature.h
│   ├── game.cpp
│   ├── gamelang.cpp
│   ├── gamestart.cpp
│   ├── hook.cpp
│   ├── inifile.cpp
│   ├── input.cpp
│   ├── inputblock.cpp
│   ├── lastinput.cpp
│   ├── layered.h
│   ├── log.cpp
│   ├── pad.cpp
│   ├── palms.cpp
│   ├── palms_data.cpp
│   ├── pausehook.cpp
│   ├── pausemenu.cpp
│   ├── question.cpp
│   ├── settings.cpp
│   ├── texthook.cpp
│   ├── ui.cpp
│   ├── window.cpp
│   └── update        o atualizador: verificar, transferir, substituir ficheiros (sem desenho)
└── features          uma pasta por correção, cada uma com o seu README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 as verificações executadas pelo test.bat
scripts               sign-update.ps1, que assina um release
```

`main.cpp` inicia uma thread que chama o `init` de cada feature uma vez e depois o `tick` num ciclo. Uma `Feature` é um nome, um `init`, um `tick` e, opcionalmente, um `start`, um `busy` e um sinalizador `first` (ver `src/shared/feature.h`). O arranque do jogo tem dois blocos: as features marcadas com `first` começam quando o jogo arrancou (`gamestart.cpp`) e as restantes só quando nenhuma delas estiver `busy`. Hoje o primeiro bloco é o atualizador e o pad cursor (o ponteiro tem de ficar escondido sobre a página do atualizador). A entrada do jogo é encontrada e escondida dele assim que o jogo arranca, para que as páginas do primeiro bloco possam impedir o jogo de reagir a elas.

Para acrescentar uma correção, crie `src/features/<name>/`, escreva uma `Feature` e acrescente-a a `src/features.cpp`. `build.bat` compila cada pasta separadamente, por isso os nomes de ficheiro podem repetir-se entre features. A única exceção a "cada pasta por si" é `src/shared/update/`, que o `build.bat` indica numa linha própria.

## Código partilhado

| Ficheiro | O que fornece |
|---|---|
| `game.cpp` | o estado do jogo lido da memória |
| `window.cpp` | encontrar a janela do jogo e saber se está à frente |
| `devices.cpp` | o dispositivo da última entrada real, descoberto pelo próprio mod: teclado e rato através de hooks de baixo nível, comandos através de XInput e Windows.Gaming.Input (PlayStation distinguido de Xbox pelo fabricante) |
| `input.cpp` | o último dispositivo de entrada (teclado ou rato contra comando, e qual comando) para os comandos no ecrã e o ponteiro, a partir de `devices.cpp` |
| `pad.cpp` | botões do comando através de SDL3 e XInput, para as teclas a que os nossos ecrãs respondem |
| `inputblock.cpp` | esconder a entrada do jogo em todos os caminhos (a tabela do launcher, SDL, XInput, mensagens e consulta de teclado) e acrescentar botões de comando ao que ele lê |
| `pausehook.cpp` | acrescentar linhas à lista de pausa do jogo enquanto a constrói, distingui-las das linhas de outros mods e detetar o Aceitar nelas (o método está em [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | pedir as duas linhas de pausa a um extensor de scripts quando está carregado um com linhas próprias |
| `texthook.cpp` | textos nossos para os rótulos do jogo |
| `pausemenu.cpp` | que linha de pausa está selecionada e (no caminho alternativo) desenhar uma linha como não selecionada com o código do próprio jogo |
| `gamelang.cpp` | o idioma definido no jogo, lido do texto do menu de pausa |
| `lastinput.cpp` | o byte que diz que tipo de dispositivo foi usado em último lugar: só é escrito, para que os comandos do jogo sigam o dispositivo encontrado por `devices.cpp` |
| `gamestart.cpp` | quando o jogo arrancou (o componente de HUD da abertura aparece, lido da memória do jogo), o que inicia os blocos de arranque, e se a abertura está no ecrã |
| `settings.cpp` | o que o jogador escolheu, no `hexabyss-update.ini` da pasta mods: o idioma, a proposta da estrela e os números de cada mod |
| `inifile.cpp` | dispõe uma secção desse ficheiro com um título e uma descrição acima de cada grupo de definições e uma explicação a seguir a cada valor, para que possa ser editado à mão (`setValue` mantém essa explicação quando um valor muda); `src/settings_layout.cpp` lista os grupos da secção do Vice Patch (uma feature que guarde aí uma definição nova acrescenta o seu grupo) e `main.cpp` executa-o uma vez no início |
| `ui.cpp` | o tipo de letra dos títulos do jogo, os comandos da barra inferior e as teclas e botões que lhes respondem |
| `question.cpp` | o painel de pergunta ao estilo do jogo, com as respostas, usado por Sair do jogo e pelo atualizador |
| `layered.h` | colocar uma janela transparente sobre a disposição 1080p do jogo e desenhar nela |
| `palms.cpp`, `palms_data.cpp` | as silhuetas de palmeiras das páginas em ecrã inteiro, a partir de duas máscaras |
| `update/` | encontrar uma versão mais recente, verificar e substituir ficheiros, e como os mods de um mesmo processo partilham a verificação (ver [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | hooks (também sobre uma função que outro mod já intercetou, com vários mods a instalar em simultâneo) e o registo |

## Compilar e experimentar

`build.bat` cria `build\dist\VicePatch.dll`. Feche o jogo, copie a DLL para a pasta `mods` dele e inicie o jogo. O registo é o `VicePatch.log` junto à DLL, e o da execução anterior é o `VicePatch.previous.log`.

`test.bat` compila e executa as verificações, que não precisam do jogo.

## Armadilhas

- `windows.h` define `near` e `small`; não os use como nomes.
- Defina `NOMINMAX` e use `std::min` e `std::max` com GDI+.
- `__try` só funciona em funções pequenas sem objetos C++ que precisem de unwinding.
- A disposição de memória do jogo vem de uma única versão. Se uma tabela não for encontrada, a feature regista-o e não faz nada.
- Outros mods intercetam as mesmas funções, muitas vezes no mesmo instante. Use `hook::installOrChain`, que lê os primeiros bytes uma vez e só escreve se continuarem iguais, e não conte com a ordem em que os hooks correm.
- As linhas acrescentadas à lista de pausa são encontradas pelo rótulo, nunca pela posição na lista: outros mods também acrescentam linhas, antes e depois.
