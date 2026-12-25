# filters

[English](../README.md) · **Português (Brasil)** · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Remove os filtros de tela do jogo: a vinheta escura, o tom de cor amarelo-esverdeado, a granulação, os efeitos de lente (franjas de cor e distorção) e a miragem de calor. Cada um mantém uma parcela do filtro do próprio jogo, de 0 (desligado) a 100 (o do jogo, o padrão).

- O timecycle do jogo entrega a cada quadro um vetor de floats e aplica os modificadores dele por cima. Um hook nessa atualização roda o código do próprio jogo e depois segura cada valor de um filtro no valor neutro, ou no valor neutro mais a parcela mantida do que o jogo deu (`filters.cpp`). Assim, um filtro apenas reduzido continua acompanhando o clima.
- Os valores são encontrados pelo hash joaat dos nomes na tabela de nomes do próprio jogo (26 valores em 5 filtros). Os valores de cada filtro estão listados em `kVars`.
- Os endereços são os da versão suportada; os primeiros bytes da função são conferidos antes de o hook entrar, e o hook não é instalado enquanto a tabela de nomes estiver vazia. Sem correspondência, os filtros não fazem nada. Uma função em que outro mod já colocou um hook também vale: o hook dos filtros entra na frente dele, e os dois rodam.
- As escolhas ficam na seção `[Vice Patch]` do `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` e `heatHaze`, cada um um número de 0 a 100. Cada um tem uma nota depois do valor dizendo o que faz, então o arquivo pode ser editado à mão: mude o número e reinicie o jogo, ou use os controles deslizantes na página Mods.
