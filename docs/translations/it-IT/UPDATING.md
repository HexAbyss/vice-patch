# Aggiornamento

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · **Italiano** · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

Dalla versione successiva alla 0.1.0-alpha, la DLL può aggiornarsi da dentro il gioco. Prima chiede e non riavvia mai il gioco.

## Cosa vedi

Quando il gioco si avvia, la DLL cerca una release più recente prima che giri qualsiasi altra cosa del mod. Il manifesto viene scaricato in background mentre il gioco carica, quindi la pagina, quando c'è, arriva appena compare l'apertura del gioco. Se ce n'è una, appare una pagina a schermo intero sopra la schermata del titolo, con a sinistra i mod che hanno un aggiornamento e a destra dettagli e note di versione di quello selezionato. Skip-start e le altre correzioni aspettano la tua risposta:

- **Aggiorna tutto** scarica i nuovi file e li mette al loro posto. La riga di ogni mod mostra una barra durante l'installazione, poi un segno di spunta o un punto esclamativo, e nel frattempo puoi spostarti tra i mod. Alla fine, **Chiudi il gioco** chiude il gioco perché si carichi la nuova versione, e **Continua a giocare** torna al gioco, già caricato.
- **Più tardi** chiude la pagina e non chiede di nuovo per un giorno.

La pagina si usa con tastiera, controller o mouse, e il gioco non riceve alcun input mentre è aperta. In basso a sinistra, una fila di schede delle lingue (frecce sinistra e destra, LB e RB sul controller, o un clic) cambia la lingua della pagina. Parte nella lingua del gioco, e la scelta viene ricordata.

Dopo un aggiornamento riuscito, la pagina propone una volta di aprire il repository nel browser per mettergli una stella. Niente viene assegnato a tuo nome: apre solo la pagina.

I file vengono controllati prima di sostituire qualcosa, e se qualcosa fallisce i vecchi file restano com'erano.

Per disattivare tutto, apri la pagina Mods dal menu di pausa e spegni "Controlla all'avvio" sotto Aggiornamenti. Vale dal prossimo avvio del gioco, e da allora non viene fatta alcuna richiesta: il controllo è saltato prima di aprire qualunque connessione. L'interruttore è `updates=0` nella sezione `[Vice Patch]` di `hexabyss-update.ini`, con le altre scelte del mod. Quello che hai scelto (la lingua, il "più tardi" di ogni mod, se la stella è stata proposta) è conservato in `hexabyss-update.ini` nella stessa cartella.

L'unica richiesta va a GitHub, quindi GitHub vede il tuo indirizzo IP e un nome client generico. Non viene inviato altro.

## Come funziona

1. L'ultima release del repository del mod contiene `update.json` (il manifesto) e `update.json.sig`. Il manifesto riporta il nome del mod, la versione, il tag della release, facoltativamente le note di versione e, per ogni file, il nome, l'allegato della release da cui proviene, lo SHA-256 e la dimensione. Le note sono un testo o un testo per lingua (fino a 16 lingue, lungo quanto consentono i 128 KiB del manifesto); la pagina mostra quello della lingua del giocatore, altrimenti la stessa lingua di un'altra regione, altrimenti l'inglese. Una riga può iniziare con un tag che la mette in una sezione: `[new]` (Novità), `[better]` (Miglioramenti), `[fix]` (Correzioni) o `[thanks]` (Ringraziamenti). La pagina scrive da sé i titoli delle sezioni nella lingua del giocatore, mostra solo le sezioni con righe e scorre quando le note sono lunghe (frecce, croce direzionale o levetta, o rotellina del mouse). Una riga senza tag appare come testo semplice sopra le sezioni.
2. La DLL scarica entrambi, verifica la firma con la chiave pubblica incorporata e ignora la release se non è firmata, non è per questo mod o non è più recente della versione installata.
3. Se si accetta, ogni file viene scaricato e la dimensione e lo SHA-256 vengono confrontati con il manifesto.
4. Su Windows una DLL caricata non si può sovrascrivere né eliminare, ma si può rinominare. Quindi `VicePatch.dll` diventa `VicePatch.dll.old`, il nuovo file prende il nome, e il `.old` viene eliminato al successivo avvio del gioco. Se un passaggio fallisce, quelli già fatti vengono annullati.

### Sicurezza

- La firma è ECDSA P-256 sullo SHA-256 del manifesto, verificata con la crittografia di Windows. Impossessarsi dell'account GitHub non basta per distribuire un aggiornamento: la chiave privata sta sul computer del manutentore, non su GitHub.
- Solo HTTPS, solo `github.com/<the mod's repository>/releases/`, solo nomi di file fatti di lettere, cifre e `. _ -`, senza cartelle.
- Una versione non superiore a quella installata viene ignorata, quindi un vecchio manifesto firmato non può riportare indietro nessuno.
- Se la DLL è stata rinominata, gli aggiornamenti restano disattivati, perché l'aggiornamento lascerebbe una seconda copia accanto a quella rinominata.

### Più mod

I mod che includono questo modulo si trovano tra loro nel gioco tramite un blocco di memoria con nome (basato sul processo). Il primo che parte è il capofila: controlla tutti i mod registrati e mostra una sola pagina con tutti gli aggiornamenti. Gli altri si registrano soltanto. Ogni aggiornamento è verificato con la chiave del mod a cui appartiene. L'interruttore di un mod (`updates=0` nella sua sezione di `hexabyss-update.ini`) impedisce che quel mod venga controllato. Il capofila fa il controllo per tutti, quindi quando il suo interruttore è spento in quel gioco non si controlla nulla.

## Pubblicare una release (manutentori)

Una sola volta: `powershell -File scripts\sign-update.ps1 -NewKey`. Salva la chiave privata in `%USERPROFILE%\update-key.json` (o nel file indicato in `UPDATE_KEY_FILE`, se è impostata) e stampa la chiave pubblica per `src/features/update/config.h`. Fai un backup della chiave privata e tienila fuori da ogni repository. Se si perde, le copie installate non potranno più essere aggiornate, perché si fidano solo della vecchia chiave pubblica.

Per ogni release:

1. Imposta `kVersion` in `src/features/update/config.h` ed esegui `build.bat`.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, aggiungendo `-Notes` per le note di versione: un testo, o `@{ en = '...'; 'pt-BR' = '...' }` per uno per lingua. Una tabella di testi funziona solo quando lo script è eseguito da un prompt di PowerShell (`.\scripts\sign-update.ps1 ...`), non tramite `powershell -File`, che la trasforma in una stringa.
3. Crea `VicePatch.zip` come prima.
4. Crea la release con il tag `v<version>` e carica `VicePatch.zip`, `update.json`, `update.json.sig` e `VicePatch.dll.upd`.

La release non va segnata come pre-release: il "latest" di GitHub le salta, e la DLL legge `releases/latest`.

## Aggiungere il modulo a un altro mod

Copia `src/shared/update/`, chiama `update::start` con nome, repository, versione, cartella, elenco dei file e chiave pubblica del mod (dall'hook `start` del mod, una volta avviato il gioco) e guida la pagina dal ciclo del mod stesso (vedi `src/features/update/update_feature.cpp`). Il modulo non disegna nulla. Viene mostrata solo la pagina del capofila, quindi agli altri mod non serve una schermata propria.

## Verifiche

`test.bat` compila ed esegue `tests\update_test.cpp`: versioni, il lettore JSON, hash e firme, lo scambio di file compresa una DLL caricata, l'annullamento in caso di errore, l'elezione del capofila, la scelta delle note di versione per lingua.

Per provare le schermate nel gioco senza una release, compila con `set CL=-DVP_UPDATE_FAKE` prima di `build.bat`. Quella compilazione finge che due mod abbiano un aggiornamento, e l'installazione dura cinque secondi, con un successo e un errore. Elimina `hexabyss-update.ini` per rivedere la pagina dopo aver scelto Più tardi o dopo la proposta della stella.
