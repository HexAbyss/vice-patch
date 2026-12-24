# Contribuire

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · [Français](../fr-FR/CONTRIBUTING.md) · [Deutsch](../de-DE/CONTRIBUTING.md) · **Italiano** · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Grazie per l'aiuto. Vice Patch è una sola DLL con correzioni e piccole aggiunte per il gioco. Ogni correzione sta nella sua cartella, quindi un contributo è di solito una cartella e una riga in un elenco.

## Hai trovato qualcosa che non va nel gioco?

Non serve scrivere codice. Se il gioco si comporta male e la patch potrebbe sistemarlo, [apri una issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) con il modulo "Fix or feature suggestion". Scrivi in che punto del gioco succede, cosa vedi e cosa ti aspettavi. Un video o uno screenshot aiutano, e anche `VicePatch.log` se è coinvolta la patch.

## Hai una correzione?

Invia una pull request. Una nuova correzione è una cartella in `src/features/<name>/` con un `README.md`, più una riga in `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) mostra com'è organizzato il codice, e i passi qui sotto coprono il resto. Se non sai se l'idea va bene, apri prima una issue e chiedi.

## Dove va una modifica

- **Una correzione o piccola aggiunta per il gioco:** qui, come cartella di una funzione in `src/features/`.
- **Traduzioni della riga di uscita:** qui, in `src/features/exit-game/strings.cpp`. Solo portoghese (Brasile) e inglese sono stati controllati sul testo del gioco, quindi è benvenuta la correzione di un madrelingua che abbia il gioco in quella lingua.

## Prima di iniziare

1. Guarda le [issue aperte](https://github.com/HexAbyss/vice-patch/issues). Se la tua idea non c'è, aprine una e scrivi cosa vuoi fare.
2. Lavora su un branch chiamato `feat/...` o `fix/...`. Non fare commit su `main`.
3. Tieni la pull request piccola e su un solo argomento.

## Cosa deve rispettare ogni modifica

- Solo offline. Niente qui può toccare il gioco online.
- Una DLL, nessun installer, nessun file in più per l'utente. L'installazione resta "copiare un file in `mods`".
- Niente file del gioco, chiavi o risorse estratte nel repository. Gli screenshot della patch in funzione vanno bene.
- Una funzione ha la sua cartella con un `README.md`. Il codice che serve a una seconda funzione passa in `src/shared/`; fino ad allora resta nella funzione.
- Scrivi codice, documentazione e messaggi di commit in inglese.

## Compilare

Servono Visual Studio o i Build Tools con "Desktop development with C++". Dalla cartella del repository:

```
build.bat
```

Produce `build\dist\VicePatch.dll`. Copiala nella cartella `mods` a gioco chiuso e prova la modifica nel gioco. [docs/DEVELOPING.md](DEVELOPING.md) spiega l'organizzazione del codice.

## Aprire la pull request

- Scrivi cosa è cambiato e perché, e come l'hai provato. Se non l'hai eseguito nel gioco, dillo.
- Collega la issue che chiude con `Closes #N`.
- Compila il modello di pull request.

Un manutentore la rivede e la unisce. Per favore, non unire la tua pull request.

## Provare

Un buon resoconto di prova è utile quanto una patch. Indica versione del gioco e del launcher, cosa hai fatto e cosa hai visto, e allega `VicePatch.log` (e `VicePatch.previous.log` quando si tratta dell'esecuzione precedente).

Contribuendo accetti che il tuo lavoro sia pubblicato con la [licenza MIT](../../../LICENSE) e che seguirai il [Codice di condotta](CODE_OF_CONDUCT.md).
