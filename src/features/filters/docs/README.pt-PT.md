# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · **Português (Portugal)** · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Remove os filtros de ecrã do jogo: a vinheta escura, o tom amarelo-esverdeado, o grão, os efeitos de lente (franjas de cor e distorção) e a miragem de calor. Cada um mantém uma parte do filtro do próprio jogo, de 0 (desligado) a 100 (o do jogo, a predefinição).

- O timecycle do jogo entrega a cada fotograma um vetor de floats e aplica os seus modificadores por cima. Um hook nessa atualização executa o código do próprio jogo e depois mantém cada valor de um filtro no valor neutro, ou no valor neutro mais a parte conservada do que o jogo deu (`filters.cpp`). Assim, um filtro apenas reduzido continua a acompanhar o tempo atmosférico.
- Os valores são encontrados pelo hash joaat dos seus nomes na tabela de nomes do próprio jogo (26 valores em 5 filtros). Os valores de cada filtro estão listados em `kVars`.
- Os endereços são os da versão suportada; os primeiros bytes da função são verificados antes de o hook entrar, e o hook não é instalado enquanto a tabela de nomes estiver vazia. Sem correspondência, os filtros não fazem nada. Uma função em que outro mod já colocou um hook também conta: o hook dos filtros entra à frente desse, e correm os dois.
- As escolhas ficam na secção `[Vice Patch]` do `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` e `heatHaze`, cada um um número de 0 a 100. Cada um tem uma nota a seguir ao valor a explicar o que faz, por isso o ficheiro pode ser editado à mão: mude o número e reinicie o jogo, ou use os controlos deslizantes na página Mods.
