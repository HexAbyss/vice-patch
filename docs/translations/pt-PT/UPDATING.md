# Atualização

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · **Português (Portugal)** · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

A partir da versão a seguir à 0.1.0-alpha, a DLL pode atualizar-se de dentro do jogo. Pergunta primeiro e nunca reinicia o jogo.

## O que vê

Quando o jogo arranca, a DLL procura uma versão mais recente antes de qualquer outra coisa do mod. O manifesto é obtido em segundo plano enquanto o jogo carrega, por isso a página, quando existe, aparece assim que surge a abertura do jogo. Se houver atualização, aparece uma página em ecrã inteiro sobre o ecrã de título, com os mods que têm atualização à esquerda e os detalhes e notas de versão do selecionado à direita. O skip-start e as outras correções esperam pela sua resposta:

- **Atualizar tudo** transfere os novos ficheiros e coloca-os no lugar. A linha de cada mod mostra uma barra durante a instalação, depois um visto ou um ponto de exclamação, e pode passar de um mod para outro entretanto. Quando termina, **Fechar o jogo** fecha o jogo para a nova versão carregar, e **Continuar jogando** volta ao jogo, que já está carregado.
- **Depois** fecha a página e não volta a perguntar durante um dia.

A página pode ser usada com teclado, comando ou rato, e o jogo não recebe qualquer entrada enquanto está aberta. No canto inferior esquerdo, uma faixa de separadores de idioma (setas para os lados, LB e RB no comando, ou um clique) muda o idioma da página. Começa no idioma do jogo, e a escolha é memorizada.

Depois de uma atualização bem-sucedida, a página propõe uma vez abrir o repositório no navegador para lhe dar uma estrela. Nada é marcado em seu nome: apenas abre a página.

Os ficheiros são verificados antes de qualquer substituição, e se algo falhar os ficheiros antigos ficam como estavam.

Para desligar tudo isto, abra a página Mods no menu de pausa e desligue "Verificar ao iniciar" em Atualizações. Conta a partir do próximo arranque do jogo, e então não é feito nenhum pedido: a verificação é saltada antes de abrir qualquer ligação. O interruptor é `updates=0` na secção `[Vice Patch]` do `hexabyss-update.ini`, junto das outras escolhas do mod. O que escolheu (o idioma, o "mais tarde" de cada mod, se a estrela foi proposta) fica no `hexabyss-update.ini` da mesma pasta.

O único pedido feito é ao GitHub, por isso o GitHub vê o seu endereço IP e um nome de cliente genérico. Nada mais é enviado.

## Como funciona

1. O release mais recente do repositório do mod tem `update.json` (o manifesto) e `update.json.sig`. O manifesto contém o nome do mod, a versão, a etiqueta do release, opcionalmente as notas de versão e, para cada ficheiro, o nome, o anexo do release de onde vem, o SHA-256 e o tamanho. As notas são um texto ou um texto por idioma (até 16 idiomas, com o tamanho que os 128 KiB do manifesto permitirem); a página mostra o do idioma do jogador, senão o mesmo idioma de outra região, senão inglês. Uma linha pode começar por uma marca que a arruma numa secção: `[new]` (Novidades), `[better]` (Melhorias), `[fix]` (Correções) ou `[thanks]` (Agradecimentos). A própria página escreve os títulos das secções no idioma do jogador, mostra apenas as secções com linhas e desloca-se quando as notas são longas (setas, direcional ou manípulo, ou a roda do rato). Uma linha sem marca aparece como texto simples acima das secções.
2. A DLL transfere os dois, verifica a assinatura com a chave pública incorporada e ignora o release se não estiver assinado, não for deste mod ou não for mais recente do que a versão instalada.
3. Com o sim, cada ficheiro é transferido e o tamanho e o SHA-256 são comparados com o manifesto.
4. No Windows, uma DLL carregada não pode ser substituída nem apagada, mas pode mudar de nome. Assim, `VicePatch.dll` passa a `VicePatch.dll.old`, o ficheiro novo fica com o nome, e o `.old` é apagado no arranque seguinte do jogo. Se algum passo falhar, os passos já feitos são anulados.

### Segurança

- A assinatura é ECDSA P-256 sobre o SHA-256 do manifesto, verificada com a criptografia do próprio Windows. Tomar a conta do GitHub não basta para distribuir uma atualização: a chave privada está na máquina do responsável, não no GitHub.
- Apenas HTTPS, apenas `github.com/<the mod's repository>/releases/`, apenas nomes de ficheiro com letras, algarismos e `. _ -`, sem pastas.
- Uma versão que não seja superior à instalada é ignorada, por isso um manifesto antigo assinado não consegue fazer ninguém recuar.
- Se a DLL tiver mudado de nome, as atualizações ficam desligadas, porque a atualização deixaria uma segunda cópia ao lado da renomeada.

### Vários mods

Os mods que trazem este módulo encontram-se dentro do jogo através de um bloco de memória com nome (com o nome do processo). O primeiro a arrancar é o líder: verifica todos os mods registados e mostra uma única página com todas as atualizações. Os outros apenas se registam. Cada atualização é verificada com a chave do mod a que pertence. O interruptor do próprio mod (`updates=0` na sua secção do `hexabyss-update.ini`) impede que seja verificado. O líder faz a verificação por todos, por isso quando o interruptor do líder está desligado nada é verificado nesse jogo.

## Publicar um release (responsáveis)

Uma única vez: `powershell -File scripts\sign-update.ps1 -NewKey`. Guarda a chave privada em `%USERPROFILE%\update-key.json` (ou no ficheiro indicado em `UPDATE_KEY_FILE`, se estiver definida) e imprime a chave pública para `src/features/update/config.h`. Faça uma cópia de segurança da chave privada e mantenha-a fora de qualquer repositório. Se se perder, as cópias instaladas nunca mais podem ser atualizadas, porque só confiam na chave pública antiga.

Para cada release:

1. Defina `kVersion` em `src/features/update/config.h` e execute `build.bat`.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, acrescentando `-Notes` para as notas de versão: um texto, ou `@{ en = '...'; 'pt-BR' = '...' }` para um por idioma. Uma tabela de textos só funciona quando o script é executado numa linha de comandos do PowerShell (`.\scripts\sign-update.ps1 ...`), não através de `powershell -File`, que a transforma numa cadeia de texto.
3. Crie o `VicePatch.zip` como antes.
4. Crie o release com a etiqueta `v<version>` e carregue `VicePatch.zip`, `update.json`, `update.json.sig` e `VicePatch.dll.upd`.

O release não pode ser marcado como pré-release: o "latest" do GitHub ignora-os, e a DLL lê `releases/latest`.

## Acrescentar o módulo a outro mod

Copie `src/shared/update/`, chame `update::start` com o nome, o repositório, a versão, a pasta, a lista de ficheiros e a chave pública do mod (no hook `start` do mod, depois de o jogo arrancar) e conduza a página a partir do ciclo do próprio mod (ver `src/features/update/update_feature.cpp`). O módulo não desenha nada. Só é mostrada a página do líder, por isso os outros mods não precisam de ecrã próprio.

## Verificações

`test.bat` compila e executa `tests\update_test.cpp`: versões, o leitor de JSON, hashes e assinaturas, troca de ficheiros incluindo uma DLL carregada, a anulação em caso de falha, a eleição do líder, a escolha das notas de versão por idioma.

Para experimentar os ecrãs no jogo sem um release, compile com `set CL=-DVP_UPDATE_FAKE` antes do `build.bat`. Essa compilação faz de conta que dois mods têm atualização, e a instalação demora cinco segundos, com um êxito e uma falha. Apague o `hexabyss-update.ini` para voltar a ver a página depois de escolher Mais tarde ou depois de a estrela ter sido proposta.
