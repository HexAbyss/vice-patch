# Vice Patch

Correzioni e piccole aggiunte in un'unica DLL. Consideralo una patch non ufficiale: ogni correzione sta nella sua cartella e si può leggere a sé.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · [Français](../fr-FR/README.md) · [Deutsch](../de-DE/README.md) · **Italiano** · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## Installazione

1. Scarica [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Estrailo nella cartella `mods` (nel launcher: **Mods > Open folder**). Lo zip contiene `VicePatch.dll` e la licenza al primo livello, quindi estrailo direttamente in `mods`.
3. Avvia il gioco.

Nessun programma di installazione, nessun prompt dei comandi, nessuna cartella in più. Per rimuoverlo, elimina `VicePatch.dll`.

Le versioni successive possono aggiornarsi da sole: la DLL cerca una nuova versione all'avvio del gioco e, a gioco caricato, mostra una pagina a schermo intero che chiede conferma prima di installare qualsiasi cosa. Per disattivarla, spegni "Controlla all'avvio" in Aggiornamenti, nella pagina Mods del menu di pausa; da quel momento non viene fatta nessuna richiesta. I dettagli sono in [docs/UPDATING.md](UPDATING.md).

## Cosa fa

- **Esci dal gioco:** una riga "Esci dal gioco" in fondo al menu di pausa, nella lingua del gioco, che apre la schermata del gioco per salvare ed uscire, annullare o uscire senza salvare (tenendo premuto). Quando il launcher indica la sua cartella dati, "Salva ed esci" controlla che lì ci sia un nuovo salvataggio automatico prima di chiudere.
- **Pagina Mods:** una riga "Mods" sopra "Esci dal gioco" apre la schermata Impostazioni del gioco con una scheda di Vice Patch, che toglie i filtri dello schermo del gioco e ha l'interruttore per il controllo degli aggiornamenti.
- **Filtri dello schermo:** la vignettatura scura, la tinta giallo-verde, la grana della pellicola, gli effetti lente e la foschia da calore, ognuno ridotto o spento dalla pagina Mods.
- **Salta l'avvio:** supera da solo la schermata del titolo scura. Sui launcher nativi con TrueKeys caricato, il ripiego da tastiera preme Invio per accettare il profilo. Un controller utilizzabile ha sempre la precedenza.
- **Puntatore con il controller:** quando giochi con un controller, il puntatore del mouse non compare più nel gioco. Torna al primo uso di tastiera o mouse.
- **Vibrazione:** con un controller, le schermate della mod rispondono a ogni spostamento e a ogni scelta con un breve impulso.
- **Aggiornamenti:** una pagina a schermo intero ti avvisa nel gioco quando esce una nuova versione e la installa se accetti. Ha un proprio selettore della lingua.

[docs/FEATURES.md](FEATURES.md) descrive ogni funzione.

Vice Patch controlla che la riga Impostazioni del menu di pausa ci sia prima di aggiungere Mods ed Esci dal gioco. Così le descrizioni e i contatori degli articoli nei negozi non compaiono più di una volta quando è Vice Patch ad aggiungere le righe.

Vice Patch funziona con i controller Xbox e PlayStation (DualSense), oltre che con tastiera e mouse. Un controller PlayStation non ha bisogno di Steam per scorrere le righe Mods ed Esci dal gioco: Vice Patch lo legge da ciò che legge il gioco stesso. Lo stesso vale per un launcher che ricava dal gioco un proprio programma Windows. Quel launcher può anche superare da solo la schermata del titolo o aggiungere una propria riga di uscita. Vice Patch disattiva entrambe quando viene caricato, così ciascuna cosa avviene una volta sola. Con la prima si disattiva anche il primo caricamento più veloce del launcher.

## Log

La DLL scrive `VicePatch.log` accanto a sé e conserva quello dell'esecuzione precedente come `VicePatch.previous.log`. Indicano quale versione e lingua ha trovato, in che stato era il menu di pausa e, nelle righe che iniziano con `diagnostic:`, la versione di Windows, i file nella cartella mods (nomi e dimensioni) e quanti altri moduli sono caricati nel processo del gioco, con quanti sono di un tipo noto per agganciarsi ai giochi. Non vengono scritti nomi di cartelle, nomi di programmi o altri dati personali, e niente esce dal tuo computer. Allegali a una segnalazione e di' quali altri mod usi. Se il gioco va in crash o qualcosa sembra sbagliato, prova una volta solo con `VicePatch.dll` nella cartella `mods`. Se funziona, rimetti gli altri mod uno alla volta fino a trovare quello che non va d'accordo con lui, e dicci qual è. I passaggi sono in [SUPPORT.md](SUPPORT.md).

## Compilazione

Visual Studio o le Build Tools con "Desktop development with C++", poi `build.bat`. La DLL è `build\dist\VicePatch.dll`. Il codice è spiegato in [docs/DEVELOPING.md](DEVELOPING.md).

Gli autori di mod che vogliono aggiungere una riga al menu di pausa possono seguire [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md), così le righe di mod diversi funzionano insieme.

## Contribuire

Hai trovato qualcosa che non va nel gioco? Apri una issue. Sai come correggerlo? Invia una pull request. Sono benvenute entrambe, e [CONTRIBUTING.md](CONTRIBUTING.md) spiega come fare. Vedi anche [SUPPORT.md](SUPPORT.md) e [SECURITY.md](SECURITY.md). Tutti i partecipanti seguono il [Codice di condotta](CODE_OF_CONDUCT.md).

## Licenza

MIT, vedi [LICENSE](../../../LICENSE).
