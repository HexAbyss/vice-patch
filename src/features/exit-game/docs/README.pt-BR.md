# exit-game

[English](../README.md) · **Português (Brasil)** · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Adiciona duas linhas ao menu de pausa, "Mods" e "Sair do jogo" (nessa ordem), e, antes de fechar, uma pergunta no estilo das perguntas de salvar e carregar do próprio jogo (um painel escuro na parte de baixo da tela com um título, um filete rosa, uma linha de texto e os comandos de sim e não). Tudo aparece no idioma do jogo.

- As duas linhas são linhas da própria lista de pausa do jogo: o jogo as monta com o código dele, então elas se movem, ficam destacadas e entram deslizando como as outras, com controle, teclado e mouse. Ficam no fim da lista, depois das linhas que outros mods colocam junto de Configurações. Confirmar, ou clicar, em Sair do jogo abre a pergunta; em Mods, abre a página Mods (`features/mods-menu`), que fica com a tela e com a entrada até ser fechada.
- Cada linha é uma cópia da linha de Configurações, feita enquanto o jogo lê a descrição da lista (`shared/pausehook.cpp`). A cópia recebe um nome que nenhuma outra linha da lista tem, porque o jogo encontra o foco de uma linha pelo nome, e um rótulo próprio, que é um hash que o jogo procura nas tabelas de texto; um hook nessa busca responde a esses hashes com o texto no idioma do jogo (`shared/texthook.cpp`), e os ícones de Sair e Jogo são os do próprio jogo. As linhas são distinguidas das outras por esse rótulo, não pela posição na lista, então continuam certas quando outros mods adicionam linhas próprias em qualquer lugar. Um hook no roteador de comandos do jogo percebe o Aceitar pressionado em uma dessas linhas e não o deixa chegar ao jogo. [PAUSE-MENU-ROWS.md](../../../../docs/translations/pt-BR/PAUSE-MENU-ROWS.md) explica o método para outros mods.
- Se a versão do jogo não for aquela de onde os endereços foram tirados, ou se um hook falhar, nada é alterado no jogo e as duas linhas são desenhadas por cima dele por uma janela transparente (`overlay.cpp`), como antes: a linha do próprio jogo passa a ser desenhada como não selecionada enquanto a nossa está selecionada (`shared/pausemenu.cpp`). O log diz qual das duas formas está em uso (`exit-game: the pause rows are ...`).
- Sim: cruz no controle / A no Xbox, Enter ou um clique no comando. Ele envia `WM_CLOSE` à janela do jogo e, se o processo ainda estiver vivo 10 segundos depois, o encerra.
- Não: círculo no controle / B no Xbox, Esc ou Backspace, ou um clique no comando.
- Os comandos mostram as teclas, os símbolos do PlayStation ou as letras do Xbox, conforme o dispositivo usado por último (`shared/devices.cpp`). Com um controle em uso, o ponteiro não aparece sobre a pergunta.
- O idioma vem de `shared/gamelang.cpp`, que lê o texto do menu de pausa do jogo uma vez a cada abertura do menu. Se não encontrar nada, usa o idioma do sistema.
- A linha selecionada é lida da memória do jogo (`pausemenu::selectedRow()`), então está certa não importa o que moveu a seleção, e o rótulo da linha diz se é uma destas duas.
- Os hooks se encadeiam com os que outros mods já colocaram nas mesmas funções e não quebram quando vários mods instalam os seus no mesmo instante (`shared/hook.cpp`).

Enquanto a pergunta está na tela, o jogo não recebe entrada de controle nem de teclado (`shared/inputblock.cpp`), então respondê-la não aperta também voltar ou confirmar no menu de pausa. Um botão mantido pressionado durante a resposta continua escondido até ser solto.

Se o loop do patch travar por um quarto de segundo, a entrada escondida é devolvida ao jogo sozinha (`inputblock::heartbeat()`), e um tick que passe de 100 ms vai para o log.

Limites: se a tabela de entrada não for encontrada neste launcher, o log avisa, e o jogo também enxerga a resposta. A ocultação funciona em todos os caminhos pelos quais um botão chega ao jogo: a tabela de controle do launcher, SDL, XInput (inclusive um controle virtual do Steam), a tabela de teclado, as mensagens de janela e de raw input e a consulta de teclas, como `shared/inputblock.cpp` descreve.

Arquivos: `exit_game.cpp` (o comportamento), `overlay.cpp` (o desenho, para o caminho alternativo), `strings.cpp` (o texto; as traduções são deste projeto, não do jogo, fora os nomes dos itens em português e inglês conferidos com o jogo).
