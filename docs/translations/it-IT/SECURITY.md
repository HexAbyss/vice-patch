# Sicurezza

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · [Français](../fr-FR/SECURITY.md) · [Deutsch](../de-DE/SECURITY.md) · **Italiano** · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch è una DLL che gira dentro il processo del gioco, quindi una falla può contare. Segnalala in privato.

## Segnalare

Usa **Security > Report a vulnerability** nella pagina GitHub di questo repository. Non aprire una issue pubblica per questo. Scrivi cosa hai trovato, come riprodurlo e quale versione hai usato.

Un manutentore risponderà appena possibile e ti dirà cosa è previsto. È un progetto piccolo, quindi non c'è un tempo di risposta fisso.

## Cosa rientra

- Il codice di questo repository (`src/` e lo script di compilazione).
- Cosa fa la DLL al processo del gioco: la memoria che legge e scrive, l'input che inietta e la finestra che disegna.

## Proteggersi come utente

- Scarica solo dalle release di questo repository o compila da te.
- Installa solo altri mod di cui ti fidi. Girano nel gioco come questo.
- La patch è solo per il gioco offline.
