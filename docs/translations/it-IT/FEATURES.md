# Funzioni

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · [Français](../fr-FR/FEATURES.md) · [Deutsch](../de-DE/FEATURES.md) · **Italiano** · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Tutto quello che fa Vice Patch, una sezione per funzione. Ogni funzione ha anche un README nella sua cartella in `src/features/` con i dettagli di come lavora.

| Funzione | Cosa fa |
|---|---|
| [Esci dal gioco](#esci-dal-gioco) | una riga "Esci dal gioco" in fondo al menu di pausa |
| [Pagina Mods](#pagina-mods) | una riga "Mods" sopra l'uscita e una pagina con le impostazioni di ogni mod |
| [Filtri dello schermo](#filtri-dello-schermo) | toglie vignettatura, tinta, grana, effetti lente e foschia da calore del gioco |
| [Salta l'apertura](#salta-lapertura) | supera da sola la schermata del titolo scura |
| [Puntatore col controller](#puntatore-col-controller) | nasconde il puntatore del mouse mentre si usa un controller |
| [Vibrazione](#vibrazione) | il controller risponde a ciò che fai nelle schermate di Vice Patch |

La mod legge la lingua impostata nel gioco, quindi la riga Esci dal gioco e la sua schermata di uscita la seguono. Se l'impostazione non si può leggere, la lingua viene dedotta dalle parole del menu di pausa.

## Esci dal gioco

Il menu di pausa non offre modo di uscire dal gioco. Questa funzione aggiunge una riga in fondo alla lista, dopo Mods.

- Selezionala scendendo da Mods o salendo da Mappa, con la croce direzionale, la levetta o le frecce. Va bene anche un clic.
- L'evidenziazione del gioco lascia la riga su cui era, quindi solo una riga appare selezionata.
- Confermando si apre l'avviso a tutto schermo del gioco, con "Salva ed esci", "Annulla" ed "Esci senza salvare". L'ultima va tenuta premuta, quindi un tocco non fa nulla. Annulla torna al menu di pausa, e uscire chiude la finestra del gioco come il suo pulsante di chiusura.
- "Salva ed esci" chiude il gioco solo dopo che il nuovo salvataggio è stato verificato su disco; dove non si trova nessuna cartella dei salvataggi, quando il gioco ha finito di salvare. Se il salvataggio non è confermato, il gioco resta aperto e la schermata propone di riprovare, annullare o uscire senza salvare.
- Quando la schermata del gioco non si può usare, Vice Patch disegna la propria domanda con sì e no. I suoi comandi mostrano lettere Xbox, simboli PlayStation o tasti, secondo cosa hai usato per ultimo, e finché è aperta il gioco non riceve input.

Dettagli: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.it-IT.md).

## Salta l'apertura

Il gioco si apre su una schermata scura e aspetta un pulsante. La patch sa dalla memoria del gioco che quell'apertura è a schermo e preme il pulsante per te, prima con il controller e con un tasto come ripiego: Maiusc, oppure Invio sui launcher nativi con TrueKeys. Poi il gioco mostra i comandi del dispositivo che hai (controller PlayStation o Xbox).

Dettagli: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.it-IT.md).

## Puntatore col controller

Il puntatore del mouse resta a schermo mentre giochi con un controller. Viene nascosto al primo input del controller e torna al primo input di tastiera o mouse. Nella schermata del titolo resta nascosto con qualunque dispositivo.

Dettagli: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.it-IT.md).

## Pagina Mods

Una riga "Mods" sta sopra "Esci dal gioco" in fondo al menu di pausa. Confermandola (o cliccandola) si apre la schermata Impostazioni del gioco con una sola scheda, Vice Patch: i filtri dello schermo e, sotto, "Controlla all'avvio" (Aggiornamenti).

- Il gioco disegna e gestisce questa schermata come il resto delle Impostazioni, con la nota sulla riga selezionata e le indicazioni dei pulsanti. I testi sono nella lingua del gioco.
- Il pulsante del gioco che ripristina il predefinito riporta la riga selezionata, e quello che ripristina tutto riporta ogni riga: i filtri a 10 (quello del gioco) e il controllo degli aggiornamenti attivo. Le impostazioni del gioco non vengono toccate.
- Le scelte vengono salvate subito in `hexabyss-update.ini`, che spiega ognuna nei commenti se preferisci modificarlo a mano.
- Quando la schermata del gioco non si può usare (per esempio, dopo un aggiornamento del gioco), Vice Patch disegna una pagina propria nello stesso stile, con le stesse impostazioni. Lì i dorsali o Q ed E cambiano mod, il pulsante o il tasto X riporta la riga al predefinito e Indietro chiude la pagina.

Dettagli: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.it-IT.md).

## Filtri dello schermo

Il gioco mette una vignettatura scura sui bordi e in alto, una tinta calda giallo-verde sull'immagine e, in alcuni effetti, grana, frange e distorsione della lente e foschia da calore sopra il terreno rovente. Ognuno ha un cursore nella scheda di Vice Patch della pagina Mods: 0 lo toglie, 10 tiene quello del gioco (il predefinito). La scelta viene ricordata.

Dettagli: [src/features/filters/README.md](../../../src/features/filters/docs/README.it-IT.md).

## Vibrazione

Quando giochi con un controller, le schermate di Vice Patch rispondono con un breve impulso dei motori.

- Pagina Mods, quando è il mod a disegnarla: un impulso all'apertura, a ogni spostamento tra le righe, a ogni cambio di valore e quando torni indietro. L1 (LB) si sente sul lato sinistro del controller, R1 (RB) su quello destro.
- Esci dal gioco: un impulso quando si apre la schermata di uscita e a ogni scelta, e un altro se il salvataggio non è confermato.
- Pagina di aggiornamento: un doppio impulso quando compare, un impulso a ogni scelta e uno alla fine che dice se l'aggiornamento è riuscito.
- Tastiera e mouse non fanno mai vibrare il controller, e non c'è un'impostazione per disattivare la vibrazione.
- È pensata per controller Xbox, DualSense, DualSense Edge e DualShock 4, via USB o Bluetooth. Finora è stata provata su un DualSense via USB.

Dettagli: [DEVELOPING.md](DEVELOPING.md).
