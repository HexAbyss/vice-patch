# update

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · **Português (Portugal)** · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Propõe uma versão mais recente numa página em ecrã inteiro, instala-a e mostra como correu. A verificação, a transferência e a substituição de ficheiros estão em `src/shared/update/`; o funcionamento completo está em [docs/UPDATING.md](../../../../docs/translations/pt-PT/UPDATING.md).

## Quando aparece

O arranque do jogo tem dois blocos (`Feature::first`, executados por `main.cpp`). O primeiro começa quando o jogo arrancou (`shared/gamestart.cpp`: o componente de HUD da abertura do jogo aparece) e contém o atualizador (e o pad cursor, que só esconde o ponteiro): procura uma versão e, se houver, mostra a página sobre o ecrã de título. O segundo bloco, que são todas as outras features (skip-start, Sair do jogo), só começa quando o primeiro termina: nenhuma atualização, o jogador escolheu Depois ou Continuar jogando, ou a atualização acabou. Se o jogador fechar o jogo, nada mais é executado.

A ordem importa porque o jogo carrega duas vezes. É sobre o primeiro carregamento que a página aparece. O segundo, depois de passado o ecrã de título, tapa qualquer janela nossa que ainda esteja aberta, seja qual for. Por isso nada pode passar o ecrã de título enquanto a página está aberta, e a página sai antes de o skip-start carregar no botão.

Se o jogador desligou a verificação (`updates=0` na secção do próprio mod no `hexabyss-update.ini`, `[Vice Patch]` junto dos filtros, que a página Mods escreve), `update::checksOff` indica-o antes de tudo: `prefetch` não faz nenhum pedido e `start` não inicia nenhuma verificação, por isso o primeiro bloco termina de imediato.

A verificação em si começa antes disso: quando a DLL é carregada, `update::prefetch` vai buscar o manifesto do próprio mod em segundo plano. O jogo demora vários segundos a carregar, por isso quando o primeiro bloco começa a resposta já está pronta e o bloco só espera a sua pausa de um segundo (os outros mods que trazem o módulo registam-se nesse tempo). Se a procura antecipada não obteve uma resposta válida (ainda sem rede), a verificação volta a procurar.

O segundo bloco não espera mais de 15 segundos por uma verificação sem resposta (sem rede, GitHub lento): a página é saltada nessa sessão e o jogo continua.

## A página

Um pôr do sol com silhuetas de palmeiras, desenhado em código a partir de duas máscaras (`src/shared/palms_data.cpp`), disposto como o ecrã de gravação do jogo: o título no canto superior esquerdo, os mods à esquerda, os detalhes e as notas de versão do mod selecionado à direita, os comandos no canto inferior direito. É uma janela transparente sobre toda a janela do jogo, que nunca toma o foco e mantém a entrada do jogo escondida enquanto está aberta.

O céu demora algumas centenas de milissegundos a desenhar, por isso é desenhado uma vez por tamanho de janela e copiado depois. Se alguma janela ficar por cima da página, esta volta para o topo e regista-o.

Passos:

1. **Perguntar:** uma linha por mod com a versão instalada e a nova. Confirmar atualiza; voltar significa mais tarde (não volta a perguntar durante um dia).
2. **A atualizar:** enquanto um mod é instalado, a sua linha mostra a parte que já chegou e uma barra em baixo; um mod à espera da vez tem um anel vazio; um mod concluído tem um visto azul-esverdeado e um que falhou, um ponto de exclamação laranja. Os detalhes à direita dizem o mesmo por palavras. A seleção pode passar de um mod para outro a qualquer momento. Voltar esconde a página e a atualização continua.
3. **Resultado:** "reinicie o jogo para concluir", ou que nada foi alterado. Fechar o jogo termina o jogo (termina o processo assim que a janela dele desaparece, ou ao fim de 10 segundos), continuar jogando esconde a página. Depois de uma atualização bem-sucedida, um terceiro comando propõe abrir o repositório no navegador para lhe dar uma estrela. É proposto uma vez por mod: `star=1` na secção do mod no `hexabyss-update.ini` impede que volte.

## Idioma

A página começa no idioma do jogo (a definição do launcher, senão o do Windows, senão o que o menu de pausa mostra) e o jogador pode mudá-lo numa faixa de separadores no canto inferior esquerdo, ao estilo das barras de separadores do jogo: setas para os lados, LB e RB (L1 e R1 na PlayStation), ou um clique num separador ou nos botões das pontas. Tem os 13 idiomas que o launcher oferece. A escolha é guardada como `language=` no `hexabyss-update.ini` e destina-se aos ecrãs dos próprios mods; a linha Sair do jogo continua a seguir o idioma do jogo.

Os textos da página estão em `strings.cpp` (as traduções são deste projeto). As notas de versão vêm do manifesto, um texto por idioma quando o responsável os fornece. Cada linha pode começar por `[new]`, `[better]`, `[fix]` ou `[thanks]`; a página agrupa as linhas sob esses títulos (os títulos estão em `strings.cpp`), por essa ordem, e salta os grupos vazios. Ver docs/UPDATING.md.

`config.h` contém o nome, o repositório, a versão e a chave pública. Se a DLL não se chamar `VicePatch.dll`, as atualizações ficam desligadas.
