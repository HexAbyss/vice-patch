# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · **Português (Portugal)** · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

O jogo abre num ecrã escuro com dois comandos em baixo (o seletor de conta e "Player") e não faz nada até o jogador carregar num botão. Esta feature carrega no botão pelo jogador.

Esta feature começa depois de a página do atualizador fechar. Usa `shared/gamestart.cpp` para verificar o HUD do título, o foco da janela e o estado de pausa. O jogo ignora a entrada nos primeiros segundos, por isso tenta de novo a cada meio segundo enquanto o título está no ecrã, até 120 tentativas. O ponteiro fica escondido nesse ecrã.

Quando a tabela de entrada do launcher está disponível e há um comando ligado, `inputblock::press` acrescenta o A à leitura do comando, para o jogo começar em modo de comando. Caso contrário, a feature usa `SendInput` para premir Shift. Em launchers nativos com o TrueKeys carregado, prime antes Enter. As atribuições de menu predefinidas do TrueKeys convertem Enter e o clique esquerdo em Espaço, que aceita o perfil. Uma atribuição personalizada para o Enter pode alterar esse comportamento.

O caminho pelo teclado verifica se a janela do jogo continua à frente antes de enviar uma tecla. O Enter espera que o utilizador largue Enter, Alt, Ctrl, Shift e as teclas Windows, para não acionar um atalho.

Um launcher que cria o seu próprio programa do Windows a partir do jogo pode passar este ecrã sozinho, antes de qualquer jogador ter um comando, e o jogo pode então indicar que o comando está desligado. A DLL desliga isso ao ser carregada (`src/main.cpp`), pelo que só esta feature passa o ecrã. O primeiro carregamento mais rápido desse launcher é desligado também.

Os comandos no ecrã do próprio jogo seguem o dispositivo encontrado por `shared/devices.cpp`: `shared/input.cpp` escreve-o, como teclado, Xbox ou PlayStation, no byte onde o launcher guarda o último tipo de entrada (`shared/lastinput.cpp`, encontrado em tempo de execução pelo padrão do código). Se o byte não for encontrado, o registo indica-o.
