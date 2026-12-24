# Aide

[English](../../../SUPPORT.md) · [Português (Brasil)](../pt-BR/SUPPORT.md) · [Português (Portugal)](../pt-PT/SUPPORT.md) · [Español (España)](../es-ES/SUPPORT.md) · [Español (México)](../es-MX/SUPPORT.md) · **Français** · [Deutsch](../de-DE/SUPPORT.md) · [Italiano](../it-IT/SUPPORT.md) · [Polski](../pl-PL/SUPPORT.md) · [Русский](../ru-RU/SUPPORT.md) · [한국어](../ko-KR/SUPPORT.md) · [简体中文](../zh-CN/SUPPORT.md) · [繁體中文](../zh-TW/SUPPORT.md)

## Quelque chose ne marche pas

1. Vérifiez que `VicePatch.dll` est dans le dossier `mods` (dans le launcher : **Mods > Open folder**) et que vous avez lancé le jeu après l'avoir copiée.
2. Dans le launcher, regardez **Mods** et **Console**. Le mod doit apparaître comme chargé.
3. Ouvrez `VicePatch.log`, à côté de la DLL. Il indique la version du jeu trouvée et l'état du menu pause. Si la version n'est pas reconnue, la DLL ne fait rien, volontairement.
4. Fermez le jeu avant de remplacer la DLL. Windows garde le fichier verrouillé tant que le jeu tourne.
5. Si le jeu plante, ne démarre pas ou que quelque chose cloche, essayez une fois avec Vice Patch seul : retirez tous les autres mods du dossier `mods` (déplacez-les ailleurs), laissez `VicePatch.dll` et lancez le jeu. Si cela marche, remettez les autres mods un par un, en lançant le jeu à chaque fois, jusqu'au retour du problème. Le dernier ajouté est celui qui ne s'entend pas avec Vice Patch.

## Toujours bloqué

Ouvrez un [rapport de bug](https://github.com/HexAbyss/vice-patch/issues/new/choose) et joignez `VicePatch.log`, la version de votre launcher et celle de Vice Patch. Indiquez les autres mods que vous utilisez et si le problème persiste avec Vice Patch seul dans le dossier `mods` (étape 5 ci-dessus). Si vous avez trouvé le mod avec lequel il ne s'entend pas, nommez-le : c'est ce qui permet de corriger pour tout le monde.

## Autres questions

Les questions sur ce que ce patch corrige ou sur sa compilation vont dans les [issues](https://github.com/HexAbyss/vice-patch/issues).
