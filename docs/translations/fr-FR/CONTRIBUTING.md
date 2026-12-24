# Contribuer

[English](../../../CONTRIBUTING.md) · [Português (Brasil)](../pt-BR/CONTRIBUTING.md) · [Português (Portugal)](../pt-PT/CONTRIBUTING.md) · [Español (España)](../es-ES/CONTRIBUTING.md) · [Español (México)](../es-MX/CONTRIBUTING.md) · **Français** · [Deutsch](../de-DE/CONTRIBUTING.md) · [Italiano](../it-IT/CONTRIBUTING.md) · [Polski](../pl-PL/CONTRIBUTING.md) · [Русский](../ru-RU/CONTRIBUTING.md) · [한국어](../ko-KR/CONTRIBUTING.md) · [简体中文](../zh-CN/CONTRIBUTING.md) · [繁體中文](../zh-TW/CONTRIBUTING.md)

Merci de votre aide. Vice Patch est une seule DLL avec des correctifs et de petits ajouts pour le jeu. Chaque correctif vit dans son propre dossier, une contribution se résume donc souvent à un dossier et une ligne dans une liste.

## Vous avez trouvé un problème dans le jeu ?

Pas besoin d'écrire du code. Si le jeu se comporte mal et que le patch pourrait le corriger, [ouvrez une issue](https://github.com/HexAbyss/vice-patch/issues/new/choose) avec le formulaire « Fix or feature suggestion ». Dites à quel endroit du jeu cela se produit, ce que vous voyez et ce que vous attendiez. Une vidéo ou une capture d'écran aide, tout comme `VicePatch.log` si le patch est en cause.

## Vous avez un correctif ?

Envoyez une pull request. Un nouveau correctif est un dossier dans `src/features/<name>/` avec un `README.md`, plus une ligne dans `src/features.cpp`. [docs/DEVELOPING.md](DEVELOPING.md) montre l'organisation du code, et les étapes ci-dessous couvrent le reste. Si vous n'êtes pas sûr que l'idée convienne, ouvrez d'abord une issue et demandez.

## Où va un changement

- **Un correctif ou un petit ajout pour le jeu :** ici, dans un dossier de fonction sous `src/features/`.
- **Traductions de la ligne de sortie :** ici, dans `src/features/exit-game/strings.cpp`. Seuls le portugais (Brésil) et l'anglais ont été vérifiés avec le texte du jeu, la correction d'un locuteur natif qui a le jeu dans cette langue est donc la bienvenue.

## Avant de commencer

1. Regardez les [issues ouvertes](https://github.com/HexAbyss/vice-patch/issues). Si votre idée n'y est pas, ouvrez-en une et dites ce que vous comptez faire.
2. Travaillez sur une branche nommée `feat/...` ou `fix/...`. Ne committez pas sur `main`.
3. Gardez la pull request petite et consacrée à un seul sujet.

## Ce que tout changement doit respecter

- Hors ligne uniquement. Rien ici ne doit toucher au jeu en ligne.
- Une DLL, pas d'installateur, aucun fichier en plus pour l'utilisateur. L'installation reste « copier un fichier dans `mods` ».
- Pas de fichiers du jeu, de clés ni de ressources extraites dans le dépôt. Les captures d'écran du patch en action sont acceptées.
- Une fonction a son propre dossier avec un `README.md`. Le code dont une seconde fonction a besoin passe dans `src/shared/` ; en attendant, il reste dans la fonction.
- Écrivez le code, la documentation et les messages de commit en anglais.

## Compiler

Il faut Visual Studio ou les Build Tools avec « Desktop development with C++ ». Depuis le dossier du dépôt :

```
build.bat
```

Cela produit `build\dist\VicePatch.dll`. Copiez-la dans le dossier `mods`, jeu fermé, et essayez votre changement dans le jeu. [docs/DEVELOPING.md](DEVELOPING.md) explique l'organisation du code.

## Ouvrir la pull request

- Dites ce qui a changé et pourquoi, et comment vous l'avez essayé. Si vous ne l'avez pas lancé dans le jeu, dites-le.
- Liez l'issue qu'elle ferme avec `Closes #N`.
- Remplissez le modèle de pull request.

Un mainteneur relit et fusionne. Merci de ne pas fusionner votre propre pull request.

## Tester

Un bon rapport de test est aussi utile qu'un correctif. Indiquez la version du jeu et du launcher, ce que vous avez fait et vu, et joignez `VicePatch.log` (et `VicePatch.previous.log` quand il s'agit du lancement précédent).

En contribuant, vous acceptez que votre travail soit publié sous la [licence MIT](../../../LICENSE) et vous suivez le [Code de conduite](CODE_OF_CONDUCT.md).
