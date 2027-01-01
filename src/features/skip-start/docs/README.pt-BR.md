# skip-start

[English](../README.md) · **Português (Brasil)** · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

O jogo abre em uma tela escura com dois comandos embaixo (o seletor de conta e "Player") e não faz nada até o jogador apertar um botão. Esta feature aperta o botão pelo jogador.

Esta feature começa depois que a página do atualizador fecha. Ela usa `shared/gamestart.cpp` para conferir o HUD do título, o foco da janela e o estado de pausa. O jogo ignora a entrada nos primeiros segundos, então ela tenta de novo a cada meio segundo enquanto o título está na tela, até 120 tentativas. O ponteiro fica escondido nessa tela.

Quando a tabela de entrada do launcher está disponível e há um controle conectado, `inputblock::press` soma o A à leitura do controle, para o jogo começar em modo controle. Caso contrário, a feature usa `SendInput` para apertar Shift. Em launchers nativos com o TrueKeys carregado, ela aperta Enter no lugar. Os atalhos de menu padrão do TrueKeys transformam Enter e o clique esquerdo em Espaço, que aceita o perfil. Um atalho personalizado para o Enter pode mudar esse comportamento.

O caminho pelo teclado confere se a janela do jogo continua na frente antes de enviar uma tecla. O Enter espera a pessoa soltar Enter, Alt, Ctrl, Shift e as teclas Windows, para não disparar um atalho.

Um launcher que monta o próprio programa do Windows a partir do jogo pode passar esta tela sozinho, antes de qualquer jogador ter um controle, e aí o jogo pode avisar que o controle está desconectado. A DLL desliga isso ao ser carregada (`src/main.cpp`), então só esta feature passa a tela. O primeiro carregamento mais rápido desse launcher é desligado junto.

Os comandos na tela do próprio jogo seguem o dispositivo encontrado por `shared/devices.cpp`: `shared/input.cpp` o grava, como teclado, Xbox ou PlayStation, no byte em que o launcher guarda o último tipo de entrada (`shared/lastinput.cpp`, encontrado em tempo de execução pelo padrão do código). Se o byte não for encontrado, o log avisa.
