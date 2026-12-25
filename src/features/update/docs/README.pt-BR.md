# update

[English](../README.md) · **Português (Brasil)** · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Oferece uma versão mais nova em uma página em tela cheia, instala e mostra como foi. A verificação, o download e a troca de arquivos ficam em `src/shared/update/`; o funcionamento completo está em [docs/UPDATING.md](../../../../docs/translations/pt-BR/UPDATING.md).

## Quando aparece

A inicialização do jogo tem dois blocos (`Feature::first`, executados por `main.cpp`). O primeiro começa quando o jogo iniciou (`shared/gamestart.cpp`: o componente de HUD da abertura do jogo aparece) e contém o atualizador (e o pad cursor, que só esconde o ponteiro): ele procura uma versão e, se houver, mostra a página sobre a tela de título. O segundo bloco, que é todas as outras features (skip-start, Sair do jogo), só começa quando o primeiro termina: nenhuma atualização, o jogador escolheu Depois ou Continuar jogando, ou a atualização acabou. Se o jogador fechar o jogo, nada mais roda.

A ordem importa porque o jogo carrega duas vezes. É sobre o primeiro carregamento que a página aparece. O segundo, depois que a tela de título é passada, cobre qualquer janela nossa que ainda esteja aberta, seja qual for. Por isso nada pode passar da tela de título enquanto a página está aberta, e a página sai antes de o skip-start apertar o botão.

Se o jogador desligou a verificação (`updates=0` na seção do próprio mod no `hexabyss-update.ini`, `[Vice Patch]` junto dos filtros, que a página Mods grava), `update::checksOff` avisa antes de qualquer coisa: `prefetch` não faz requisição e `start` não inicia verificação, então o primeiro bloco termina na hora.

A verificação em si começa antes disso: quando a DLL é carregada, `update::prefetch` busca o manifesto do próprio mod em segundo plano. O jogo leva vários segundos para carregar, então quando o primeiro bloco começa a resposta já está pronta e o bloco só espera sua pausa de um segundo (os outros mods que trazem o módulo se registram nesse tempo). Se a busca antecipada não obteve uma resposta válida (ainda sem rede), a verificação busca de novo.

O segundo bloco não espera mais de 15 segundos por uma verificação sem resposta (sem rede, GitHub lento): a página é pulada naquela sessão e o jogo segue.

## A página

Um pôr do sol com silhuetas de palmeiras, desenhado em código a partir de duas máscaras (`src/shared/palms_data.cpp`), organizado como a tela de salvar do jogo: o título no canto superior esquerdo, os mods à esquerda, os detalhes e as notas de versão do mod selecionado à direita, os comandos no canto inferior direito. É uma janela transparente sobre toda a janela do jogo, que nunca toma o foco e mantém a entrada do jogo escondida enquanto está aberta.

O céu leva algumas centenas de milissegundos para ser desenhado, então é desenhado uma vez por tamanho de janela e copiado depois. Se alguma janela ficar por cima da página, ela volta para o topo e registra no log.

Etapas:

1. **Perguntar:** uma linha por mod com a versão instalada e a nova. Confirmar atualiza; voltar significa depois (não pergunta de novo por um dia).
2. **Atualizando:** enquanto um mod é instalado, a linha dele mostra quanto já chegou e uma barra na parte de baixo; um mod esperando a vez tem um anel vazio; um mod concluído tem um visto azul-esverdeado e um que falhou, um ponto de exclamação laranja. Os detalhes à direita dizem o mesmo em palavras. A seleção pode passar de um mod a outro a qualquer momento. Voltar esconde a página e a atualização continua.
3. **Resultado:** "reinicie o jogo para concluir", ou que nada foi alterado. Fechar o jogo encerra o jogo (encerra o processo assim que a janela dele some, ou depois de 10 segundos), continuar jogando esconde a página. Depois de uma atualização que deu certo, um terceiro comando oferece abrir o repositório no navegador para dar uma estrela. Isso é oferecido uma vez por mod: `star=1` na seção do mod no `hexabyss-update.ini` impede que volte.

## Idioma

A página começa no idioma do jogo (a configuração do launcher, senão o do Windows, senão o que o menu de pausa mostra) e o jogador pode trocá-lo por uma faixa de abas no canto inferior esquerdo, no estilo das barras de abas do jogo: setas para os lados, LB e RB (L1 e R1 no PlayStation), ou um clique em uma aba ou nos botões das pontas. Ela tem os 13 idiomas que o launcher oferece. A escolha é salva como `language=` no `hexabyss-update.ini` e vale para as telas dos próprios mods; a linha Sair do jogo continua seguindo o idioma do jogo.

Os textos da página estão em `strings.cpp` (as traduções são deste projeto). As notas de versão vêm do manifesto, um texto por idioma quando o mantenedor os fornece. Cada linha pode começar com `[new]`, `[better]`, `[fix]` ou `[thanks]`; a página agrupa as linhas sob esses títulos (os títulos estão em `strings.cpp`), nessa ordem, e pula os grupos vazios. Veja docs/UPDATING.md.

`config.h` guarda o nome, o repositório, a versão e a chave pública. Se a DLL não se chamar `VicePatch.dll`, as atualizações ficam desligadas.
