# Sécurité

[English](../../../SECURITY.md) · [Português (Brasil)](../pt-BR/SECURITY.md) · [Português (Portugal)](../pt-PT/SECURITY.md) · [Español (España)](../es-ES/SECURITY.md) · [Español (México)](../es-MX/SECURITY.md) · **Français** · [Deutsch](../de-DE/SECURITY.md) · [Italiano](../it-IT/SECURITY.md) · [Polski](../pl-PL/SECURITY.md) · [Русский](../ru-RU/SECURITY.md) · [한국어](../ko-KR/SECURITY.md) · [简体中文](../zh-CN/SECURITY.md) · [繁體中文](../zh-TW/SECURITY.md)

Vice Patch est une DLL qui s'exécute dans le processus du jeu, une faille peut donc compter. Merci de la signaler en privé.

## Signaler

Utilisez **Security > Report a vulnerability** sur la page GitHub de ce dépôt. N'ouvrez pas d'issue publique pour cela. Dites ce que vous avez trouvé, comment le reproduire et quelle version vous utilisiez.

Un mainteneur répondra dès que possible et vous dira ce qui est prévu. C'est un petit projet, il n'y a donc pas de délai de réponse fixe.

## Ce qui est concerné

- Le code de ce dépôt (`src/` et le script de compilation).
- Ce que la DLL fait au processus du jeu : la mémoire qu'elle lit et écrit, les entrées qu'elle injecte et la fenêtre qu'elle dessine.

## Rester en sécurité en tant qu'utilisateur

- Téléchargez uniquement depuis les releases de ce dépôt ou compilez vous-même.
- N'installez que d'autres mods de confiance. Ils s'exécutent dans le jeu comme celui-ci.
- Le patch est réservé au jeu hors ligne.
