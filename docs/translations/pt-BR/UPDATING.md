# Atualização

[English](../../UPDATING.md) · **Português (Brasil)** · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

A partir da versão seguinte à 0.1.0-alpha, a DLL pode se atualizar de dentro do jogo. Ela pergunta antes e nunca reinicia o jogo.

## O que você vê

Quando o jogo inicia, a DLL procura uma versão mais nova antes de qualquer outra coisa do mod rodar. O manifesto é buscado em segundo plano enquanto o jogo carrega, então a página, quando há uma, aparece assim que a abertura do jogo surge. Se houver atualização, uma página em tela cheia aparece sobre a tela de título, com os mods que têm atualização à esquerda e os detalhes e as notas de versão do selecionado à direita. O skip-start e as outras correções esperam você responder:

- **Atualizar tudo** baixa os novos arquivos e os coloca no lugar. A linha de cada mod mostra uma barra durante a instalação, depois um visto ou um ponto de exclamação, e você pode passar de um mod a outro nesse tempo. Quando termina, **Fechar o jogo** fecha o jogo para a nova versão carregar, e **Continuar jogando** volta ao jogo, que já está carregado.
- **Depois** fecha a página e não pergunta de novo por um dia.

A página pode ser usada com teclado, controle ou mouse, e o jogo não recebe nenhuma entrada enquanto ela está aberta. No canto inferior esquerdo, uma faixa de abas de idioma (setas para os lados, LB e RB no controle, ou um clique) muda o idioma da página. Ela começa no idioma do jogo, e a escolha é lembrada.

Depois de uma atualização que deu certo, a página oferece uma vez abrir o repositório no navegador para você dar uma estrela. Nada é marcado em seu nome: ela só abre a página.

Os arquivos são conferidos antes de qualquer substituição, e se algo falhar os arquivos antigos continuam como estavam.

Para desligar tudo isso, abra a página Mods pelo menu de pausa e desligue "Verificar ao iniciar" em Atualizações. Vale a partir do próximo início do jogo, e então nenhuma requisição é feita: a verificação é pulada antes de qualquer conexão. A chave é `updates=0` na seção `[Vice Patch]` do `hexabyss-update.ini`, junto das outras escolhas do mod. O que você escolheu (o idioma, o "depois" de cada mod, se a estrela foi oferecida) fica no `hexabyss-update.ini` da mesma pasta.

A única requisição feita é para o GitHub, então o GitHub vê seu endereço IP e um nome de cliente genérico. Nada mais é enviado.

## Como funciona

1. O release mais recente do repositório do mod tem `update.json` (o manifesto) e `update.json.sig`. O manifesto traz o nome do mod, a versão, a tag do release, opcionalmente as notas de versão e, para cada arquivo, o nome, o asset do release de onde vem, o SHA-256 e o tamanho. As notas são um texto ou um texto por idioma (até 16 idiomas, com o tamanho que os 128 KiB do manifesto permitirem); a página mostra o do idioma do jogador, senão o mesmo idioma de outra região, senão inglês. Uma linha pode começar com uma marca que a coloca em uma seção: `[new]` (Novidades), `[better]` (Melhorias), `[fix]` (Correções) ou `[thanks]` (Agradecimentos). A própria página escreve os títulos das seções no idioma do jogador, mostra só as seções que têm linhas e rola quando as notas são longas (setas, direcional ou analógico, ou a roda do mouse). Uma linha sem marca aparece como texto simples acima das seções.
2. A DLL baixa os dois, confere a assinatura com a chave pública embutida nela e ignora o release se não estiver assinado, não for deste mod ou não for mais novo que a versão instalada.
3. Com o sim, cada arquivo é baixado e o tamanho e o SHA-256 são comparados com o manifesto.
4. No Windows, uma DLL carregada não pode ser sobrescrita nem apagada, mas pode ser renomeada. Então `VicePatch.dll` vira `VicePatch.dll.old`, o arquivo novo assume o nome, e o `.old` é apagado no próximo início do jogo. Se algum passo falhar, os passos já feitos são desfeitos.

### Segurança

- A assinatura é ECDSA P-256 sobre o SHA-256 do manifesto, conferida com a criptografia do próprio Windows. Tomar a conta do GitHub não basta para publicar uma atualização: a chave privada fica na máquina do mantenedor, não no GitHub.
- Somente HTTPS, somente `github.com/<the mod's repository>/releases/`, somente nomes de arquivo feitos de letras, dígitos e `. _ -`, sem pastas.
- Uma versão que não seja maior que a instalada é ignorada, então um manifesto antigo assinado não consegue voltar ninguém para trás.
- Se a DLL tiver sido renomeada, as atualizações ficam desligadas, porque a atualização deixaria uma segunda cópia ao lado da renomeada.

### Vários mods

Os mods que trazem este módulo se encontram dentro do jogo por um bloco de memória nomeado (com o nome do processo). O primeiro a iniciar é o líder: ele verifica todos os mods registrados e mostra uma única página que lista todas as atualizações. Os outros só se registram. Cada atualização é verificada com a chave do mod a que pertence. A chave do próprio mod (`updates=0` na seção dele no `hexabyss-update.ini`) impede que ele seja verificado. O líder faz a verificação por todos, então quando a chave do líder está desligada nada é verificado naquele jogo.

## Publicando um release (mantenedores)

Uma única vez: `powershell -File scripts\sign-update.ps1 -NewKey`. Isso salva a chave privada em `%USERPROFILE%\update-key.json` (ou no arquivo indicado em `UPDATE_KEY_FILE`, se estiver definida) e imprime a chave pública para `src/features/update/config.h`. Faça backup da chave privada e mantenha-a fora de qualquer repositório. Se ela for perdida, as cópias instaladas nunca mais poderão ser atualizadas, porque só confiam na chave pública antiga.

Para cada release:

1. Defina `kVersion` em `src/features/update/config.h` e execute `build.bat`.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, acrescentando `-Notes` para as notas de versão: um texto, ou `@{ en = '...'; 'pt-BR' = '...' }` para um por idioma. Uma tabela de textos só funciona quando o script é executado a partir de um prompt do PowerShell (`.\scripts\sign-update.ps1 ...`), não por `powershell -File`, que a transforma em uma string.
3. Gere o `VicePatch.zip` como antes.
4. Crie o release com a tag `v<version>` e envie `VicePatch.zip`, `update.json`, `update.json.sig` e `VicePatch.dll.upd`.

O release não pode ser marcado como pré-release: o "latest" do GitHub os ignora, e a DLL lê `releases/latest`.

## Adicionando o módulo a outro mod

Copie `src/shared/update/`, chame `update::start` com o nome, o repositório, a versão, a pasta, a lista de arquivos e a chave pública do mod (no hook `start` do mod, depois que o jogo iniciou) e conduza a página pelo loop do próprio mod (veja `src/features/update/update_feature.cpp`). O módulo não desenha nada. Só a página do líder é mostrada, então os outros mods não precisam de tela própria.

## Verificações

`test.bat` compila e executa `tests\update_test.cpp`: versões, o leitor de JSON, hashes e assinaturas, troca de arquivos inclusive de uma DLL carregada, o desfazer em caso de falha, a eleição do líder, a escolha das notas de versão por idioma.

Para experimentar as telas no jogo sem um release, compile com `set CL=-DVP_UPDATE_FAKE` antes do `build.bat`. Essa compilação finge que dois mods têm atualização, e a instalação leva cinco segundos, com um sucesso e uma falha. Apague o `hexabyss-update.ini` para ver a página de novo depois de escolher Depois ou depois que a estrela foi oferecida.
