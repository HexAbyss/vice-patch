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

La lingua del gioco viene letta dal testo del suo menu di pausa, quindi la riga Esci dal gioco e la sua domanda seguono la lingua impostata nel gioco.

## Esci dal gioco

Il menu di pausa non offre modo di uscire dal gioco. Questa funzione aggiunge una riga in fondo alla lista, dopo Mods.

- Selezionala scendendo da Mods o salendo da Mappa, con la croce direzionale, la levetta o le frecce. Va bene anche un clic.
- L'evidenziazione del gioco lascia la riga su cui era, quindi solo una riga appare selezionata.
- Confermando si apre una domanda nello stile di quelle di salvataggio e caricamento del gioco. Sì chiude la finestra del gioco come il suo pulsante di chiusura; No torna al menu.
- I comandi mostrano lettere Xbox, simboli PlayStation o tasti, secondo cosa hai usato per ultimo.
- Finché la domanda è aperta il gioco non riceve input, quindi rispondere non preme anche un pulsante nel menu.

Dettagli: [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.it-IT.md).

## Salta l'apertura

Il gioco si apre su una schermata scura e aspetta un pulsante. La patch sa dalla memoria del gioco che quell'apertura è a schermo e preme il pulsante per te, prima con il controller e con Maiusc come ripiego. Poi il gioco mostra i comandi del dispositivo che hai (controller PlayStation o Xbox).

Dettagli: [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.it-IT.md).

## Puntatore col controller

Il puntatore del mouse resta a schermo mentre giochi con un controller. Viene nascosto al primo input del controller e torna al primo input di tastiera o mouse. Nella schermata del titolo resta nascosto con qualunque dispositivo.

Dettagli: [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.it-IT.md).

## Pagina Mods

Una riga "Mods" sta sopra "Esci dal gioco" in fondo al menu di pausa. Confermandola (o cliccandola) si apre una pagina fatta come la pagina Impostazioni del gioco: i mod sono le schede in alto, le impostazioni del mod selezionato sono le righe a sinistra e a destra c'è una nota sulla riga selezionata.

- Su e giù cambiano riga, sinistra e destra cambiano un valore (tenendo premuto si ripetono), i dorsali o Q ed E cambiano mod, il pulsante o il tasto X riporta la riga al predefinito e Indietro chiude la pagina.
- Tutto è anche cliccabile. La pagina ha cursori, interruttori, scelte e pulsanti di opzione, nello stile del gioco.
- La scheda di Vice Patch ha i filtri dello schermo e, sotto, "Controlla all'avvio" (Aggiornamenti). Le scelte sono conservate in `hexabyss-update.ini`, che spiega ognuna nei commenti se preferisci modificarlo a mano.
- La pagina è nella lingua del gioco e copre il menu di pausa mentre è aperta; intanto il gioco non riceve input.

Dettagli: [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.it-IT.md).

## Filtri dello schermo

Il gioco mette una vignettatura scura sui bordi e in alto, una tinta calda giallo-verde sull'immagine e, in alcuni effetti, grana, frange e distorsione della lente e foschia da calore sopra il terreno rovente. Ognuno ha un cursore nella scheda di Vice Patch della pagina Mods: 0 lo toglie, 10 tiene quello del gioco (il predefinito). La scelta viene ricordata.

Dettagli: [src/features/filters/README.md](../../../src/features/filters/docs/README.it-IT.md).
