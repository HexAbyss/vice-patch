# Vice Patch

Des correctifs et de petits ajouts dans une seule DLL. Voyez-le comme un patch non officiel : chaque correctif a son propre dossier et se lit séparément.

![Vice Patch](../../../art/vice-patch-banner.png)

[English](../../../README.md) · [Português (Brasil)](../pt-BR/README.md) · [Português (Portugal)](../pt-PT/README.md) · [Español (España)](../es-ES/README.md) · [Español (México)](../es-MX/README.md) · **Français** · [Deutsch](../de-DE/README.md) · [Italiano](../it-IT/README.md) · [Polski](../pl-PL/README.md) · [Русский](../ru-RU/README.md) · [한국어](../ko-KR/README.md) · [简体中文](../zh-CN/README.md) · [繁體中文](../zh-TW/README.md)

## Installation

1. Téléchargez [VicePatch.zip](https://github.com/HexAbyss/vice-patch/releases/latest/download/VicePatch.zip).
2. Extrayez-le dans le dossier `mods` (dans le launcher : **Mods > Open folder**). Le zip contient `VicePatch.dll` et la licence à la racine, extrayez-le donc directement dans `mods`.
3. Lancez le jeu.

Pas d'installateur, pas d'invite de commandes, pas de dossier en plus. Pour le retirer, supprimez `VicePatch.dll`.

Les versions suivantes peuvent se mettre à jour toutes seules : la DLL cherche une nouvelle version au lancement du jeu et, une fois le jeu chargé, affiche une page en plein écran qui demande votre accord avant d'installer quoi que ce soit. Pour la désactiver, coupez « Vérifier au démarrage » dans Mises à jour, sur la page Mods du menu pause ; plus aucune requête n'est envoyée ensuite. Les détails sont dans [docs/UPDATING.md](UPDATING.md).

## Ce qu'il fait

- **Quitter le jeu :** une ligne « Quitter le jeu » à la fin du menu pause, dans la langue du jeu, qui ouvre l'écran du jeu pour sauvegarder et quitter, annuler ou quitter sans sauvegarder (appui maintenu). Quand le launcher indique son dossier de données, « Sauvegarder et quitter » vérifie qu'une nouvelle sauvegarde automatique s'y trouve avant de fermer.
- **Page Mods :** une ligne « Mods » au-dessus de « Quitter le jeu » ouvre l'écran Paramètres du jeu avec un onglet Vice Patch, qui retire les filtres d'écran du jeu et contient l'interrupteur de la vérification des mises à jour.
- **Filtres d'écran :** le vignettage sombre, la teinte jaune-vert, le grain de film, les effets d'objectif et le mirage de chaleur, chacun atténué ou désactivé depuis la page Mods.
- **Passer l'écran d'accueil :** franchit tout seul l'écran titre sombre. Sur les launchers natifs avec TrueKeys chargé, le recours au clavier appuie sur Entrée pour accepter le profil. Une manette utilisable reste prioritaire.
- **Pointeur et manette :** quand vous jouez à la manette, le pointeur de la souris n'apparaît plus dans le jeu. Il revient à la première action au clavier ou à la souris.
- **Vibrations :** à la manette, les écrans propres au mod répondent à chaque déplacement et à chaque choix par une brève impulsion.
- **Mises à jour :** une page en plein écran vous prévient en jeu quand une nouvelle version sort et l'installe si vous acceptez. Elle a son propre choix de langue.

[docs/FEATURES.md](FEATURES.md) décrit chaque fonction.

Vice Patch vérifie que la ligne Paramètres du menu pause est bien là avant d'ajouter Mods et Quitter le jeu. Ainsi, les descriptions et les compteurs d'articles des boutiques n'apparaissent pas plusieurs fois quand Vice Patch ajoute lui-même les lignes.

Vice Patch fonctionne avec les manettes Xbox et PlayStation (DualSense), ainsi qu'au clavier et à la souris. Une manette PlayStation n'a pas besoin de Steam pour parcourir les lignes Mods et Quitter le jeu : Vice Patch la lit à partir de ce que lit le jeu lui-même. Il en va de même avec un launcher qui fabrique son propre programme Windows à partir du jeu. Ce launcher peut aussi passer l'écran titre tout seul ou ajouter sa propre ligne de sortie. Vice Patch désactive les deux à son chargement, pour que chaque chose n'arrive qu'une fois. Le premier chargement plus rapide du launcher est désactivé avec la première.

## Journaux

La DLL écrit `VicePatch.log` à côté d'elle et conserve celui du lancement précédent sous le nom `VicePatch.previous.log`. Ils indiquent la version et la langue trouvées, l'état du menu pause et, dans les lignes qui commencent par `diagnostic:`, la version de Windows, les fichiers du dossier mods (noms et tailles) et le nombre d'autres modules chargés dans le processus du jeu, avec combien sont d'un type connu pour intercepter les jeux. Aucun nom de dossier, nom de programme ni autre donnée personnelle n'est écrit, et rien ne quitte votre ordinateur. Joignez-les à un rapport de bug et indiquez les autres mods que vous utilisez. Si le jeu plante ou si quelque chose semble anormal, essayez une fois avec seulement `VicePatch.dll` dans le dossier `mods`. Si cela fonctionne, remettez les autres mods un par un pour trouver celui qui ne s'entend pas avec lui, et dites-nous lequel. Les étapes sont dans [SUPPORT.md](SUPPORT.md).

## Compilation

Visual Studio ou les Build Tools avec « Desktop development with C++ », puis `build.bat`. La DLL est `build\dist\VicePatch.dll`. Le code est expliqué dans [docs/DEVELOPING.md](DEVELOPING.md).

Les auteurs de mods qui veulent ajouter une ligne au menu pause peuvent suivre [docs/PAUSE-MENU-ROWS.md](PAUSE-MENU-ROWS.md), pour que les lignes de différents mods fonctionnent ensemble.

## Contribuer

Vous avez trouvé un problème dans le jeu ? Ouvrez une issue. Vous savez le corriger ? Envoyez une pull request. Les deux sont les bienvenues, et [CONTRIBUTING.md](CONTRIBUTING.md) explique comment faire. Voyez aussi [SUPPORT.md](SUPPORT.md) et [SECURITY.md](SECURITY.md). Tous les participants suivent le [Code de conduite](CODE_OF_CONDUCT.md).

## Licence

MIT, voir [LICENSE](../../../LICENSE).
