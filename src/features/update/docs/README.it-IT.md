# update

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · **Italiano** · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Propone una versione più recente in una pagina a schermo intero, la installa e mostra com'è andata. Il controllo, lo scaricamento e la sostituzione dei file sono in `src/shared/update/`; il funzionamento completo è in [docs/UPDATING.md](../../../../docs/translations/it-IT/UPDATING.md).

## Quando compare

L'avvio del gioco ha due blocchi (`Feature::first`, eseguiti da `main.cpp`). Il primo parte quando il gioco si è avviato (`shared/gamestart.cpp`: compare il componente HUD dell'apertura del gioco) e contiene l'aggiornamento (e il pad cursor, che nasconde soltanto il puntatore): cerca una versione e, se c'è, mostra la pagina sopra la schermata del titolo. Il secondo blocco, cioè tutte le altre funzioni (skip-start, Esci dal gioco), parte solo quando il primo è finito: nessun aggiornamento, il giocatore ha scelto Più tardi o Continua a giocare, oppure l'aggiornamento è terminato. Se il giocatore chiude il gioco, non parte nient'altro.

L'ordine conta perché il gioco carica due volte. La pagina compare sopra il primo caricamento. Il secondo, superata la schermata del titolo, copre qualsiasi nostra finestra ancora aperta, qualunque sia. Quindi nulla può superare la schermata del titolo mentre la pagina è aperta, e la pagina è sparita prima che skip-start prema il suo pulsante.

Se il giocatore ha disattivato il controllo (`updates=0` nella sezione del mod di `hexabyss-update.ini`, `[Vice Patch]` insieme ai filtri, scritta dalla pagina Mods), `update::checksOff` lo dice prima di tutto: `prefetch` non fa richieste e `start` non avvia controlli, quindi il primo blocco finisce subito.

Il controllo vero e proprio parte prima: quando la DLL viene caricata, `update::prefetch` scarica in background il manifesto del mod. Il gioco impiega diversi secondi a caricare, quindi quando parte il primo blocco la risposta è pronta e il blocco aspetta solo la sua pausa di un secondo (in quel tempo si registrano gli altri mod che hanno il modulo). Se la richiesta anticipata non ha avuto una risposta valida (rete non ancora disponibile), il controllo la ripete.

Il secondo blocco non aspetta più di 15 secondi un controllo senza risposta (niente rete, GitHub lento): la pagina viene saltata per quella sessione e il gioco va avanti.

## La pagina

Un tramonto con sagome di palme, disegnato via codice da due maschere (`src/shared/palms_data.cpp`), impaginato come la schermata di salvataggio del gioco: il titolo in alto a sinistra, i mod a sinistra, i dettagli e le note di versione del mod selezionato a destra, i comandi in basso a destra. È una finestra trasparente sopra tutta la finestra del gioco che non prende mai il focus e tiene nascosto l'input del gioco finché è aperta.

Il cielo richiede qualche centinaio di millisecondi per essere disegnato, quindi viene disegnato una volta per dimensione di finestra e poi copiato. Se una finestra finisce sopra la pagina, questa torna in primo piano e lo registra.

Passaggi:

1. **Domanda:** una riga per mod con la versione installata e quella nuova. Conferma aggiorna; indietro significa più tardi (non chiede di nuovo per un giorno).
2. **Aggiornamento:** mentre un mod si installa, la sua riga mostra la parte arrivata e una barra in basso; un mod in attesa ha un anello vuoto; uno completato ha un segno di spunta verde acqua e uno fallito un punto esclamativo arancione. I dettagli a destra dicono lo stesso a parole. La selezione può spostarsi tra i mod in qualsiasi momento. Indietro nasconde la pagina e l'aggiornamento continua.
3. **Risultato:** "riavvia il gioco per completare", oppure che non è stato modificato nulla. Chiudi il gioco termina il gioco (termina il processo appena la sua finestra scompare, o dopo 10 secondi), continua a giocare nasconde la pagina. Dopo un aggiornamento riuscito, un terzo comando propone di aprire il repository nel browser per mettergli una stella. Viene proposto una volta per mod: `star=1` nella sezione del mod di `hexabyss-update.ini` impedisce che ricompaia.

## Lingua

La pagina parte nella lingua del gioco (l'impostazione del launcher, altrimenti quella di Windows, altrimenti quella del menu di pausa) e il giocatore può cambiarla con una fila di schede in basso a sinistra, nello stile delle barre di schede del gioco: frecce sinistra e destra, LB e RB (L1 e R1 su PlayStation), o un clic su una scheda o sui tasti alle estremità. Ha le 13 lingue offerte dal launcher. La scelta viene salvata come `language=` in `hexabyss-update.ini` e vale per le schermate dei mod; la riga Esci dal gioco continua a seguire la lingua del gioco.

I testi della pagina sono in `strings.cpp` (le traduzioni sono di questo progetto). Le note di versione arrivano dal manifesto, un testo per lingua quando chi mantiene il mod li fornisce. Ogni riga può iniziare con `[new]`, `[better]`, `[fix]` o `[thanks]`; la pagina raggruppa le righe sotto quei titoli (i titoli sono in `strings.cpp`), in quest'ordine, e salta i gruppi vuoti. Vedi docs/UPDATING.md.

`config.h` contiene il nome, il repository, la versione e la chiave pubblica. Se la DLL non si chiama `VicePatch.dll`, gli aggiornamenti restano disattivati.
