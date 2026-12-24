# Adicionando uma linha ao menu de pausa

[English](../../PAUSE-MENU-ROWS.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](../es-MX/PAUSE-MENU-ROWS.md) · [Français](../fr-FR/PAUSE-MENU-ROWS.md) · [Deutsch](../de-DE/PAUSE-MENU-ROWS.md) · [Italiano](../it-IT/PAUSE-MENU-ROWS.md) · [Polski](../pl-PL/PAUSE-MENU-ROWS.md) · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

Qualquer mod pode adicionar uma linha à lista de pausa do jogo, e cada um é escrito sem conhecer os outros. O jogo não os coordena, então linhas que funcionam sozinhas podem quebrar juntas: um rótulo cai na linha errada, duas linhas acendem ao mesmo tempo, um clique abre a tela de outro mod. O Vice Patch adiciona suas linhas (Mods e Sair do jogo) da forma descrita nesta página, e elas continuam certas quando outros mods adicionam linhas antes ou depois. Se todos os mods seguirem as mesmas regras, mods que nunca ouviram falar um do outro continuam compatíveis.

Os endereços e deslocamentos desta versão do jogo estão em [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), que também é o exemplo funcionando.

## Como o jogo monta a lista

Toda vez que o menu de pausa abre, o jogo lê uma descrição de layout: seis linhas (de Mapa a Configurações), cada uma com os próprios filhos, e um painel empilhado oculto no fim. Uma função de parser lê a descrição e, logo depois, os widgets são anexados. A lista tem um widget de linha para cada linha da descrição.

Uma linha é adicionada copiando a descrição da linha de Configurações com a função de cópia do próprio jogo e ligando a cópia à descrição antes que o parser a leia. O jogo então constrói, posiciona e anima a cópia como as linhas dele. Uma cópia começa com três coisas que pertencem a Configurações e precisam mudar: um nome, um rótulo e um ícone.

## Regras

1. Ligue a cópia depois da última linha, antes do painel empilhado. Um lugar fixo, como "a sétima linha", é onde todos os outros mods também colocam a deles. Pelo mesmo motivo, não exija que a descrição tenha exatamente sete filhos: linhas de outros mods podem já estar lá.
2. Dê à cópia um nome que ninguém mais use. O jogo encontra o foco e os comandos de uma linha pelo nome, e cópias da mesma descrição começam com o mesmo nome. Com dois nomes iguais, as duas linhas acendem juntas. O nome é um texto em um buffer que pertence à cópia, então sobrescreva os dois últimos caracteres com `~` e uma letra que nenhuma outra linha da descrição use. Leia os nomes delas antes. Um dígito como `~1` é a primeira escolha de muitos mods, então evite dígitos.
3. Dê à linha um rótulo próprio. O rótulo é um hash que o jogo procura nas tabelas de texto. Escolha um hash fora das do jogo e responda a ele no hook de busca de texto (o Vice Patch usa `0x56504D00` mais um número de posição). Esse rótulo também é a identidade da linha: dali em diante, a linha é aquela que o mostra.
4. Encontre sua linha pelo que ela é, não por onde está. A lista nem sempre é a descrição linha por linha, porque outros mods podem adicionar widgets direto na lista depois que ela é anexada. Uma cópia recém-anexada ainda mostra o rótulo de Configurações, e a linha de Configurações do próprio jogo vem antes dela. Então as linhas adicionadas são as últimas que ainda mostram o rótulo de Configurações. Depois de rotulada, reconheça a linha pelo rótulo dela.
5. Defina o rótulo e o ícone depois que a função original de anexação retornar. Os hooks instalados antes do seu já terão feito o trabalho deles, e o que colocarem na sua linha não permanece.
6. Capture o Aceitar somente na sua linha. No hook de comandos, confira pelo rótulo se a linha selecionada é a sua e repasse todos os outros comandos sem mexer. Leia a linha selecionada da memória do jogo (veja `pausemenu::selectedRow()`), não de onde o ponteiro está.
7. Deixe em paz as linhas que você não adicionou. Nenhum rótulo, ícone, nome ou ação em uma linha que não é sua.
8. Faça o hook pensando nos outros mods. Os mods iniciam juntos e interceptam as mesmas funções. Quando a função já começa com um salto, encadeie-se nele: seu hook chama como original o destino daquele salto. Leia os primeiros 8 bytes uma vez, monte o trampolim a partir dessa cópia e escreva o salto somente se os bytes continuarem iguais (um compare-and-swap); se não, recomece a partir do que estiver lá. `hook::installOrChain` faz isso.
9. Se uma verificação falhar, não mude nada. Quando os bytes não são os esperados, ou a lista ou as linhas não são encontradas, o menu de pausa fica como o jogo o faz.

## O que ainda está fora de alcance

Um mod que escolhe a linha por um lugar fixo ou reaproveita um nome pode quebrar as linhas de mods que fazem o mesmo. Seguir estas regras mantém a sua linha correta nessa companhia; não conserta as deles.

## Conferindo uma linha

Inicie o jogo com o seu mod e um ou mais mods que adicionem linhas. A ordem em que os mods instalam os hooks muda de uma execução para outra, então inicie algumas vezes. Depois confira, com teclado, mouse e controle:

- cada linha mostra o próprio texto e ícone;
- só uma barra de destaque acende por vez, e as setas passam por todas as linhas;
- cada linha abre a própria tela, e a linha de Configurações abre Configurações;
- o log do seu mod mostra os hooks instalados e nenhuma falha.
