# Desenvolvimento

[English](../../DEVELOPING.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/DEVELOPING.md) · [Español (España)](../es-ES/DEVELOPING.md) · [Español (México)](../es-MX/DEVELOPING.md) · [Français](../fr-FR/DEVELOPING.md) · [Deutsch](../de-DE/DEVELOPING.md) · [Italiano](../it-IT/DEVELOPING.md) · [Polski](../pl-PL/DEVELOPING.md) · [Русский](../ru-RU/DEVELOPING.md) · [한국어](../ko-KR/DEVELOPING.md) · [简体中文](../zh-CN/DEVELOPING.md) · [繁體中文](../zh-TW/DEVELOPING.md)

## Organização

```
src
├── main.cpp          a entrada da DLL e o loop; não conhece nenhuma feature
├── features.cpp      a lista de features, uma linha cada
├── features.h
├── shared            código usado por mais de uma feature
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
│   └── update        o atualizador: verificar, baixar, substituir arquivos (sem desenho)
└── features          uma pasta por correção, cada uma com o próprio README.md
    ├── exit-game
    ├── filters
    ├── mods-menu
    ├── pad-cursor
    ├── skip-start
    └── update
tests                 as verificações executadas pelo test.bat
scripts               sign-update.ps1, que assina um release
```

`main.cpp` inicia uma thread que chama o `init` de cada feature uma vez e depois o `tick` em um loop. Uma `Feature` é um nome, um `init`, um `tick` e, opcionalmente, um `start`, um `busy` e uma marca `first` (veja `src/shared/feature.h`). A inicialização do jogo tem dois blocos: as features marcadas com `first` começam quando o jogo iniciou (`gamestart.cpp`) e as demais só quando nenhuma delas está mais `busy`. Hoje o primeiro bloco é o atualizador e o pad cursor (o ponteiro precisa ficar escondido sobre a página do atualizador). A entrada do jogo é encontrada e escondida dele assim que o jogo inicia, para que as páginas do primeiro bloco possam impedir que o jogo reaja a elas.

Para adicionar uma correção, crie `src/features/<name>/`, escreva uma `Feature` e adicione-a a `src/features.cpp`. `build.bat` compila cada pasta separadamente, então nomes de arquivo podem se repetir entre features. A única exceção a "cada pasta sozinha" é `src/shared/update/`, que o `build.bat` lista em uma linha própria.

## Código compartilhado

| Arquivo | O que oferece |
|---|---|
| `game.cpp` | o estado do jogo lido da memória |
| `window.cpp` | encontrar a janela do jogo e saber se está na frente |
| `devices.cpp` | o dispositivo da última entrada real, descoberto pelo próprio mod: teclado e mouse por hooks de baixo nível, controles por XInput e Windows.Gaming.Input (PlayStation distinguido de Xbox pelo fabricante) |
| `input.cpp` | o último dispositivo de entrada (teclado ou mouse contra controle, e qual controle) para os comandos na tela e o ponteiro, a partir de `devices.cpp` |
| `pad.cpp` | botões do controle por SDL3 e XInput, para as teclas a que nossas telas respondem |
| `inputblock.cpp` | esconder a entrada do jogo em todos os caminhos (a tabela do launcher, SDL, XInput, mensagens e consulta de teclado) e somar botões de controle ao que ele lê |
| `pausehook.cpp` | adicionar linhas à lista de pausa do jogo enquanto ele a monta, distingui-las das linhas de outros mods e perceber o Aceitar nelas (o método está em [PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md)) |
| `extenderrows.cpp` | pedir as duas linhas de pausa a um extensor de scripts quando há um carregado com linhas próprias |
| `texthook.cpp` | textos nossos para os rótulos do jogo |
| `pausemenu.cpp` | qual linha de pausa está selecionada e (no caminho alternativo) desenhar uma linha como não selecionada com o código do próprio jogo |
| `gamelang.cpp` | o idioma definido no jogo, lido do texto do menu de pausa |
| `lastinput.cpp` | o byte que diz que tipo de dispositivo foi usado por último: só é escrito, para que os comandos do jogo sigam o dispositivo encontrado por `devices.cpp` |
| `gamestart.cpp` | quando o jogo iniciou (o componente de HUD da abertura aparece, lido da memória do jogo), o que começa os blocos de inicialização, e se a abertura está na tela |
| `settings.cpp` | o que o jogador escolheu, no `hexabyss-update.ini` da pasta mods: o idioma, a oferta da estrela e os números de cada mod |
| `inifile.cpp` | monta uma seção desse arquivo com um título e uma descrição acima de cada grupo de configurações e uma explicação depois de cada valor, para que possa ser editado à mão (`setValue` mantém essa explicação quando um valor muda); `src/settings_layout.cpp` lista os grupos da seção do Vice Patch (uma feature que guarda ali uma configuração nova adiciona o seu grupo) e `main.cpp` o executa uma vez no início |
| `ui.cpp` | a fonte de títulos do jogo, os comandos da barra inferior e as teclas e botões que respondem a eles |
| `question.cpp` | o painel de pergunta no estilo do jogo, com as respostas, usado por Sair do jogo e pelo atualizador |
| `layered.h` | posicionar uma janela transparente sobre o layout 1080p do jogo e desenhar nela |
| `palms.cpp`, `palms_data.cpp` | as silhuetas de palmeiras das páginas em tela cheia, a partir de duas máscaras |
| `update/` | encontrar uma versão mais nova, verificar e substituir arquivos, e como os mods de um mesmo processo dividem a verificação (veja [UPDATING.md](UPDATING.md)) |
| `hook.cpp`, `log.cpp` | hooks (inclusive sobre uma função que outro mod já interceptou, com vários mods instalando ao mesmo tempo) e o log |

## Compilar e testar

`build.bat` gera `build\dist\VicePatch.dll`. Feche o jogo, copie a DLL para a pasta `mods` dele e inicie o jogo. O log é o `VicePatch.log` ao lado da DLL, e o da execução anterior é o `VicePatch.previous.log`.

`test.bat` compila e executa as verificações, que não precisam do jogo.

## Armadilhas

- `windows.h` define `near` e `small`; não os use como nomes.
- Defina `NOMINMAX` e use `std::min` e `std::max` com GDI+.
- `__try` só funciona em funções pequenas sem objetos C++ que precisem de unwinding.
- O layout de memória do jogo vem de uma única versão. Se uma tabela não for encontrada, a feature registra isso no log e não faz nada.
- Outros mods interceptam as mesmas funções, muitas vezes no mesmo instante. Use `hook::installOrChain`, que lê os primeiros bytes uma vez e só escreve se continuarem iguais, e não conte com a ordem em que os hooks rodam.
- As linhas adicionadas à lista de pausa são encontradas pelo rótulo, nunca pela posição na lista: outros mods também adicionam linhas, antes e depois.
