# Assistenza

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · [Français](../fr-FR/SUPPORT.md) · [Deutsch](../de-DE/SUPPORT.md) · **Italiano** · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Qualcosa non funziona

1. Controlla che `VicePatch.dll` sia nella cartella `mods` (nel launcher: **Mods > Open folder**) e di aver avviato il gioco dopo averla copiata.
2. Nel launcher guarda **Mods** e **Console**. Il mod deve risultare caricato.
3. Apri `VicePatch.log`, accanto alla DLL. Dice quale versione del gioco ha trovato e in che stato era il menu di pausa. Se la versione non è riconosciuta, la DLL non fa nulla di proposito.
4. Chiudi il gioco prima di sostituire la DLL. Windows tiene il file bloccato mentre il gioco è in esecuzione.
5. Se il gioco va in crash, non parte o qualcosa sembra sbagliato, prova una volta solo con Vice Patch: togli tutti gli altri mod dalla cartella `mods` (spostali altrove), lascia `VicePatch.dll` e avvia il gioco. Se funziona, rimetti gli altri mod uno alla volta, avviando il gioco ogni volta, finché il problema ritorna. L'ultimo aggiunto è quello che non va d'accordo con Vice Patch.

## Ancora bloccato

Apri una [segnalazione di bug](https://github.com/HexAbyss/vice-patch/issues/new/choose) e allega `VicePatch.log`, la versione del launcher e quella di Vice Patch. Scrivi quali altri mod usi e se il problema resta anche con solo Vice Patch nella cartella `mods` (passo 5 qui sopra). Se hai trovato il mod con cui non va d'accordo, nominalo: è quello che permette di sistemarlo per tutti.

## Altre domande

Le domande su cosa corregge questa patch o su come si compila vanno nelle [issue](https://github.com/HexAbyss/vice-patch/issues).
