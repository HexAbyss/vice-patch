# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · **Italiano** · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Toglie i filtri dello schermo del gioco: la vignettatura scura, la tinta giallo-verde, la grana della pellicola, gli effetti lente (frange di colore e distorsione) e la foschia da calore. Ognuno conserva una parte del filtro del gioco, da 0 (spento) a 100 (quello del gioco, il predefinito).

- Il timecycle del gioco fornisce a ogni fotogramma un array di float e vi applica sopra i suoi modificatori. Un hook su quell'aggiornamento esegue il codice del gioco, poi tiene ogni valore di un filtro al suo valore neutro, o al valore neutro più la parte conservata di quello che ha dato il gioco (`filters.cpp`). Così un filtro solo attenuato continua a seguire il meteo.
- I valori vengono trovati tramite l'hash joaat dei loro nomi nella tabella dei nomi del gioco (26 valori in 5 filtri). I valori di ogni filtro sono elencati in `kVars`.
- Gli indirizzi sono quelli della versione supportata; i primi byte della funzione vengono controllati prima di inserire l'hook, e l'hook non viene installato finché la tabella dei nomi è vuota. Senza corrispondenza i filtri non fanno nulla. Vale anche una funzione su cui un altro mod ha già messo un hook: quello dei filtri va davanti a quello, e vengono eseguiti entrambi.
- Le scelte sono conservate nella sezione `[Vice Patch]` di `hexabyss-update.ini`: `vignette`, `colourFilter`, `filmGrain`, `lensEffects` e `heatHaze`, ognuno un numero da 0 a 100. Ognuno ha una nota dopo il valore che dice cosa fa, quindi il file si può modificare a mano: cambia il numero e riavvia il gioco, oppure usa i cursori nella pagina Mods.
