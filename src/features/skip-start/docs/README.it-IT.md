# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · **Italiano** · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Il gioco si apre su una schermata scura con due comandi in basso (la scelta dell'account e "Player") e non fa nulla finché il giocatore non preme un pulsante. Questa funzione preme il pulsante al posto suo.

Questa funzione parte dopo che la pagina dell'aggiornamento si è chiusa. Usa `shared/gamestart.cpp` per controllare l'HUD del titolo, il focus della finestra e lo stato di pausa. Il gioco ignora l'input nei primi secondi, quindi riprova ogni mezzo secondo finché il titolo è a schermo, fino a 120 tentativi. Il puntatore resta nascosto in quella schermata.

Quando la tabella di input del launcher è disponibile e un controller è collegato, `inputblock::press` aggiunge A alla lettura del controller, così il gioco parte in modalità controller. Altrimenti la funzione usa `SendInput` per premere Maiusc. Sui launcher nativi con TrueKeys caricato preme invece Invio. Le assegnazioni standard dei menu di TrueKeys associano Invio e il clic sinistro alla barra spaziatrice, che accetta il profilo. Un'assegnazione personalizzata di Invio può cambiare questo comportamento.

Il percorso da tastiera controlla che la finestra del gioco sia ancora in primo piano prima di inviare un tasto. Invio aspetta che vengano rilasciati Invio, Alt, Ctrl, Maiusc e i tasti Windows, per non attivare una scorciatoia.

Un launcher che crea un proprio programma Windows a partire dal gioco può superare questa schermata da solo, prima che un giocatore abbia un controller, e il gioco può allora dire che il controller è scollegato. La DLL lo disattiva quando viene caricata (`src/main.cpp`), così solo questa funzione supera la schermata. Si disattiva insieme anche il primo caricamento più veloce di quel launcher.

I comandi a schermo del gioco seguono il dispositivo trovato da `shared/devices.cpp`: `shared/input.cpp` lo scrive, come tastiera, Xbox o PlayStation, nel byte in cui il launcher tiene l'ultimo tipo di input (`shared/lastinput.cpp`, trovato durante l'esecuzione tramite il suo schema di codice). Se il byte non viene trovato, il log lo dice.
