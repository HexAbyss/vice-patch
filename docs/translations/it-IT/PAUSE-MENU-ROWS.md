# Aggiungere una riga al menu di pausa

[English](../../PAUSE-MENU-ROWS.md) · [Português (Brasil)](../pt-BR/PAUSE-MENU-ROWS.md) · [Português (Portugal)](../pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](../es-MX/PAUSE-MENU-ROWS.md) · [Français](../fr-FR/PAUSE-MENU-ROWS.md) · [Deutsch](../de-DE/PAUSE-MENU-ROWS.md) · **Italiano** · [Polski](../pl-PL/PAUSE-MENU-ROWS.md) · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

Qualsiasi mod può aggiungere una riga alla lista di pausa del gioco, e ognuno è scritto senza conoscere gli altri. Il gioco non li coordina, quindi righe che funzionano da sole possono rompersi insieme: un'etichetta finisce sulla riga sbagliata, due righe si accendono insieme, un clic apre la schermata di un altro mod. Vice Patch aggiunge le sue righe (Mods ed Esci dal gioco) come descrive questa pagina, e restano corrette quando altri mod aggiungono righe prima o dopo. Se tutti i mod seguono le stesse regole, mod che non si sono mai sentiti nominare restano compatibili.

Gli indirizzi e gli offset di questa versione del gioco sono in [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), che è anche l'esempio funzionante.

## Come il gioco costruisce la lista

Ogni volta che il menu di pausa si apre, il gioco legge una descrizione di layout: sei righe (da Mappa a Impostazioni), ognuna con i propri figli, e per ultimo un pannello impilato nascosto. Una funzione di parsing legge la descrizione e un attimo dopo vengono collegati i widget. La lista contiene un widget di riga per ogni riga della descrizione.

Una riga si aggiunge copiando la descrizione della riga Impostazioni con la funzione di copia del gioco e collegando la copia nella descrizione prima che il parser la legga. Il gioco poi costruisce, posiziona e anima la copia come le proprie righe. Una copia parte con tre cose che appartengono a Impostazioni e vanno cambiate: un nome, un'etichetta e un'icona.

## Regole

1. Collega la copia dopo l'ultima riga, prima del pannello impilato. Un posto fisso come "la settima riga" è dove ogni altro mod mette anche la sua. Per lo stesso motivo, non pretendere che la descrizione abbia esattamente sette figli: potrebbero esserci già righe di altri mod.
2. Dai alla copia un nome che nessun altro usa. Il gioco trova il focus e i comandi di una riga dal nome, e le copie di una stessa descrizione partono con lo stesso nome. Con due nomi uguali, entrambe le righe si accendono insieme. Il nome è un testo in un buffer che appartiene alla copia, quindi sovrascrivi gli ultimi due caratteri con `~` e una lettera che nessun'altra riga della descrizione usa. Leggi prima i loro nomi. Una cifra come `~1` è la prima scelta di molti mod, quindi evita le cifre.
3. Dai alla riga un'etichetta tua. L'etichetta è un hash che il gioco cerca nelle sue tabelle di testo. Scegli un hash fuori da quelle del gioco e rispondi nell'hook della ricerca del testo (Vice Patch usa `0x56504D00` più un numero di posto). Quell'etichetta è anche l'identità della riga: da lì in poi la riga è quella che la mostra.
4. Trova la tua riga da ciò che è, non da dove sta. La lista non corrisponde sempre riga per riga alla descrizione, perché altri mod possono aggiungere widget direttamente alla lista dopo il collegamento. Una copia appena collegata mostra ancora l'etichetta Impostazioni, e la riga Impostazioni del gioco viene prima. Quindi le righe aggiunte sono le ultime che mostrano ancora l'etichetta Impostazioni. Una volta etichettata, riconosci la riga dalla sua etichetta.
5. Imposta etichetta e icona dopo il ritorno della funzione originale di collegamento. Gli hook installati prima del tuo hanno allora già fatto il loro lavoro, e ciò che mettono sulla tua riga non resta.
6. Prendi la conferma solo sulla tua riga. Nell'hook dei comandi controlla dall'etichetta che la riga selezionata sia la tua e lascia passare intatto ogni altro comando. Leggi la riga selezionata dalla memoria del gioco (vedi `pausemenu::selectedRow()`), non da dove si trova il puntatore.
7. Non toccare le righe che non hai aggiunto. Nessuna etichetta, icona, nome o azione su una riga che non è tua.
8. Aggancia pensando agli altri mod. I mod partono insieme e agganciano le stesse funzioni. Quando la funzione inizia già con un salto, accodati: il tuo hook chiama come originale ciò che quel salto raggiunge. Leggi i primi 8 byte una volta, costruisci il trampolino da quella copia e scrivi il salto solo se i byte sono ancora gli stessi (un compare-and-swap); altrimenti ricomincia da quello che c'è. `hook::installOrChain` fa questo.
9. Se un controllo fallisce, non cambiare nulla. Quando i byte non sono quelli attesi, o la lista o le righe non si trovano, il menu di pausa resta come lo fa il gioco.

## Cosa resta fuori portata

Un mod che sceglie la riga con un posto fisso o riusa un nome può rompere le righe dei mod che fanno lo stesso. Seguire queste regole mantiene corretta la tua riga in quella compagnia; non può riparare le loro.

## Controllare una riga

Avvia il gioco con il tuo mod e uno o più mod che aggiungono righe. L'ordine in cui i mod installano gli hook cambia da un avvio all'altro, quindi avvialo qualche volta. Poi controlla, con tastiera, mouse e controller:

- ogni riga mostra il proprio testo e la propria icona;
- si accende una sola barra di evidenziazione alla volta, e le frecce passano per tutte le righe;
- ogni riga apre la propria schermata, e la riga Impostazioni apre le Impostazioni;
- il log del tuo mod mostra gli hook installati e nessun errore.
