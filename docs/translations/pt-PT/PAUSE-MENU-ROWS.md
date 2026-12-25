# Acrescentar uma linha ao menu de pausa

[English](../../PAUSE-MENU-ROWS.md) · [Português (Brasil)](../pt-BR/PAUSE-MENU-ROWS.md) · **Português (Portugal)** · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](../es-MX/PAUSE-MENU-ROWS.md) · [Français](../fr-FR/PAUSE-MENU-ROWS.md) · [Deutsch](../de-DE/PAUSE-MENU-ROWS.md) · [Italiano](../it-IT/PAUSE-MENU-ROWS.md) · [Polski](../pl-PL/PAUSE-MENU-ROWS.md) · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

Qualquer mod pode acrescentar uma linha à lista de pausa do jogo, e cada um é escrito sem conhecer os outros. O jogo não os coordena, por isso linhas que funcionam sozinhas podem partir-se em conjunto: um rótulo cai na linha errada, duas linhas acendem ao mesmo tempo, um clique abre o ecrã de outro mod. O Vice Patch acrescenta as suas linhas (Mods e Sair do jogo) da forma descrita nesta página, e elas continuam certas quando outros mods acrescentam linhas antes ou depois. Se todos os mods seguirem as mesmas regras, mods que nunca ouviram falar uns dos outros mantêm-se compatíveis.

Os endereços e deslocamentos desta versão do jogo estão em [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), que é também o exemplo a funcionar.

## Como o jogo constrói a lista

Sempre que o menu de pausa abre, o jogo lê uma descrição de disposição: seis linhas (de Mapa a Configurações), cada uma com os seus filhos, e um painel empilhado oculto no fim. Uma função de parser lê a descrição e, logo a seguir, os widgets são anexados. A lista tem um widget de linha para cada linha da descrição.

Uma linha é acrescentada copiando a descrição da linha das Configurações com a função de cópia do próprio jogo e ligando a cópia à descrição antes de o parser a ler. O jogo constrói, posiciona e anima então a cópia como as suas próprias linhas. Uma cópia começa com três coisas que pertencem às Configurações e têm de mudar: um nome, um rótulo e um ícone.

## Regras

1. Ligue a cópia depois da última linha, antes do painel empilhado. Um lugar fixo, como "a sétima linha", é onde todos os outros mods também põem a sua. Pelo mesmo motivo, não exija que a descrição tenha exatamente sete filhos: podem já lá estar linhas de outros mods.
2. Dê à cópia um nome que mais ninguém use. O jogo encontra o foco e os comandos de uma linha pelo nome, e cópias da mesma descrição começam com o mesmo nome. Com dois nomes iguais, as duas linhas acendem juntas. O nome é um texto num buffer que pertence à cópia, por isso escreva por cima dos dois últimos caracteres um `~` e uma letra que nenhuma outra linha da descrição use. Leia primeiro os nomes delas. Um algarismo como `~1` é a primeira escolha de muitos mods, por isso evite algarismos.
3. Dê à linha um rótulo próprio. O rótulo é um hash que o jogo procura nas tabelas de texto. Escolha um hash fora das do jogo e responda-lhe no hook de procura de texto (o Vice Patch usa `0x56504D00` mais um número de posição). Esse rótulo é também a identidade da linha: a partir daí, a linha é a que o mostra.
4. Encontre a sua linha pelo que ela é, não por onde está. A lista nem sempre é a descrição linha por linha, porque outros mods podem acrescentar widgets diretamente à lista depois de ela ser anexada. Uma cópia acabada de anexar ainda mostra o rótulo das Configurações, e a linha das Configurações do próprio jogo vem antes dela. Por isso as linhas acrescentadas são as últimas que ainda mostram o rótulo das Configurações. Depois de rotulada, reconheça a linha pelo seu rótulo.
5. Defina o rótulo e o ícone depois de a função original de anexação regressar. Os hooks instalados antes do seu já terão feito o trabalho deles, e o que puserem na sua linha não fica.
6. Capture o Aceitar apenas na sua linha. No hook de comandos, confirme pelo rótulo que a linha selecionada é a sua e passe todos os outros comandos sem lhes mexer. Leia a linha selecionada da memória do jogo (ver `pausemenu::selectedRow()`), não de onde está o ponteiro.
7. Não mexa nas linhas que não acrescentou. Nenhum rótulo, ícone, nome ou ação numa linha que não é sua.
8. Faça o hook a pensar nos outros mods. Os mods arrancam juntos e intercetam as mesmas funções. Quando a função já começa com um salto, encadeie-se nele: o seu hook chama como original o destino desse salto. Leia os primeiros 8 bytes uma vez, construa o trampolim a partir dessa cópia e escreva o salto apenas se os bytes continuarem iguais (um compare-and-swap); se não, recomece a partir do que lá estiver. `hook::installOrChain` faz isto.
9. Se uma verificação falhar, não altere nada. Quando os bytes não são os esperados, ou a lista ou as linhas não são encontradas, o menu de pausa fica como o jogo o faz.

## O que continua fora do alcance

Um mod que escolha a linha por um lugar fixo ou reutilize um nome pode partir as linhas de mods que fazem o mesmo. Seguir estas regras mantém a sua linha certa nessa companhia; não conserta as deles.

## Confirmar uma linha

Inicie o jogo com o seu mod e um ou mais mods que acrescentem linhas. A ordem em que os mods instalam os hooks muda de uma execução para outra, por isso inicie algumas vezes. Depois confirme, com teclado, rato e comando:

- cada linha mostra o seu texto e ícone;
- só uma barra de realce acende de cada vez, e as setas passam por todas as linhas;
- cada linha abre o seu ecrã, e a linha das Configurações abre as Configurações;
- o registo do seu mod mostra os hooks instalados e nenhuma falha.
