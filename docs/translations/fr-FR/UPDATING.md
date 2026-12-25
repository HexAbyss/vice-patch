# Mise à jour

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · [Español (México)](../es-MX/UPDATING.md) · **Français** · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

À partir de la version qui suit la 0.1.0-alpha, la DLL peut se mettre à jour depuis le jeu. Elle demande d'abord et ne redémarre jamais le jeu.

## Ce que vous voyez

Quand le jeu démarre, la DLL cherche une version plus récente avant que quoi que ce soit d'autre du mod ne tourne. Le manifeste est récupéré en arrière-plan pendant le chargement du jeu, la page, quand il y en a une, arrive donc dès que l'ouverture du jeu s'affiche. S'il y en a une, une page en plein écran apparaît sur l'écran titre, avec à gauche les mods qui ont une mise à jour et à droite les détails et notes de version de celui qui est sélectionné. Skip-start et les autres correctifs attendent votre réponse :

- **Tout mettre à jour** télécharge les nouveaux fichiers et les met en place. La ligne de chaque mod montre une barre pendant l'installation, puis une coche ou un point d'exclamation, et vous pouvez passer d'un mod à l'autre pendant ce temps. Une fois terminé, **Fermer le jeu** ferme le jeu pour que la nouvelle version se charge, et **Continuer à jouer** revient au jeu, déjà chargé.
- **Plus tard** ferme la page et ne redemande pas pendant un jour.

La page se pilote au clavier, à la manette ou à la souris, et le jeu ne reçoit aucune commande tant qu'elle est affichée. En bas à gauche, une bande d'onglets de langue (flèches gauche et droite, LB et RB à la manette, ou un clic) change la langue de la page. Elle commence dans la langue du jeu, et le choix est retenu.

Après une mise à jour réussie, la page propose une fois d'ouvrir le dépôt dans le navigateur pour lui mettre une étoile. Rien n'est étoilé à votre place : elle ouvre seulement la page.

Les fichiers sont vérifiés avant tout remplacement, et en cas d'échec les anciens fichiers restent tels quels.

Pour tout désactiver, ouvrez la page Mods depuis le menu pause et coupez « Vérifier au démarrage » sous Mises à jour. L'effet s'applique au prochain démarrage du jeu, et aucune requête n'est alors faite : la vérification est sautée avant l'ouverture de toute connexion. L'interrupteur est `updates=0` dans la section `[Vice Patch]` de `hexabyss-update.ini`, avec les autres choix du mod. Ce que vous avez choisi (la langue, le « plus tard » de chaque mod, si l'étoile a été proposée) est conservé dans `hexabyss-update.ini` du même dossier.

La seule requête envoyée va à GitHub, GitHub voit donc votre adresse IP et un nom de client générique. Rien d'autre n'est transmis.

## Comment ça marche

1. La dernière release du dépôt du mod contient `update.json` (le manifeste) et `update.json.sig`. Le manifeste donne le nom du mod, la version, le tag de la release, éventuellement les notes de version et, pour chaque fichier, son nom, la pièce jointe de la release dont il vient, son SHA-256 et sa taille. Les notes sont un texte ou un texte par langue (jusqu'à 16 langues, aussi long que le permettent les 128 KiB du manifeste) ; la page affiche celui de la langue du joueur, sinon la même langue d'une autre région, sinon l'anglais. Une ligne peut commencer par une balise qui la range dans une section : `[new]` (Nouveautés), `[better]` (Améliorations), `[fix]` (Corrections) ou `[thanks]` (Remerciements). La page écrit elle-même les titres de section dans la langue du joueur, n'affiche que les sections qui ont des lignes et défile quand les notes sont longues (flèches, croix ou stick, ou molette de la souris). Une ligne sans balise est affichée en texte simple au-dessus des sections.
2. La DLL télécharge les deux, vérifie la signature avec la clé publique intégrée et ignore la release si elle n'est pas signée, n'est pas pour ce mod ou n'est pas plus récente que la version installée.
3. Si vous acceptez, chaque fichier est téléchargé et sa taille et son SHA-256 sont comparés au manifeste.
4. Sous Windows, une DLL chargée ne peut être ni écrasée ni supprimée, mais elle peut être renommée. `VicePatch.dll` devient donc `VicePatch.dll.old`, le nouveau fichier prend le nom, et le `.old` est supprimé au prochain démarrage du jeu. Si une étape échoue, les étapes déjà faites sont annulées.

### Sécurité

- La signature est en ECDSA P-256 sur le SHA-256 du manifeste, vérifiée avec la cryptographie de Windows. Prendre le contrôle du compte GitHub ne suffit pas pour diffuser une mise à jour : la clé privée est sur la machine du mainteneur, pas sur GitHub.
- HTTPS uniquement, `github.com/<the mod's repository>/releases/` uniquement, seulement des noms de fichiers faits de lettres, de chiffres et de `. _ -`, sans dossiers.
- Une version qui n'est pas supérieure à la version installée est ignorée, un ancien manifeste signé ne peut donc faire revenir personne en arrière.
- Si la DLL a été renommée, les mises à jour restent désactivées, car la mise à jour laisserait une seconde copie à côté de la copie renommée.

### Plusieurs mods

Les mods qui embarquent ce module se trouvent entre eux dans le jeu grâce à un bloc de mémoire nommé (d'après le processus). Le premier à démarrer est le chef : il vérifie tous les mods enregistrés et affiche une seule page qui liste toutes les mises à jour. Les autres ne font que s'enregistrer. Chaque mise à jour est vérifiée avec la clé du mod auquel elle appartient. L'interrupteur propre à un mod (`updates=0` dans sa section de `hexabyss-update.ini`) empêche ce mod d'être vérifié. Le chef fait la vérification pour tous, donc quand son propre interrupteur est coupé, rien n'est vérifié dans ce jeu.

## Publier une release (mainteneurs)

Une seule fois : `powershell -File scripts\sign-update.ps1 -NewKey`. Cela enregistre la clé privée dans `%USERPROFILE%\update-key.json` (ou dans le fichier indiqué par `UPDATE_KEY_FILE`, si elle est définie) et affiche la clé publique pour `src/features/update/config.h`. Sauvegardez la clé privée et gardez-la hors de tout dépôt. Si elle est perdue, les copies installées ne pourront plus jamais être mises à jour, car elles ne font confiance qu'à l'ancienne clé publique.

Pour chaque release :

1. Réglez `kVersion` dans `src/features/update/config.h` et lancez `build.bat`.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, en ajoutant `-Notes` pour les notes de version : un texte, ou `@{ en = '...'; 'pt-BR' = '...' }` pour un par langue. Une table de textes ne fonctionne que si le script est lancé depuis une invite PowerShell (`.\scripts\sign-update.ps1 ...`), pas via `powershell -File`, qui la transforme en chaîne.
3. Créez `VicePatch.zip` comme avant.
4. Créez la release avec le tag `v<version>` et envoyez `VicePatch.zip`, `update.json`, `update.json.sig` et `VicePatch.dll.upd`.

La release ne doit pas être marquée comme préversion : le « latest » de GitHub les saute, et la DLL lit `releases/latest`.

## Ajouter le module à un autre mod

Copiez `src/shared/update/`, appelez `update::start` avec le nom, le dépôt, la version, le dossier, la liste des fichiers et la clé publique du mod (depuis le hook `start` du mod, une fois le jeu démarré) et pilotez la page depuis la boucle du mod (voir `src/features/update/update_feature.cpp`). Le module ne dessine rien. Seule la page du chef est affichée, les autres mods n'ont donc pas besoin d'écran à eux.

## Vérifications

`test.bat` compile et lance `tests\update_test.cpp` : les versions, le lecteur JSON, les hashs et signatures, l'échange de fichiers y compris une DLL chargée, l'annulation en cas d'échec, l'élection du chef, le choix des notes de version par langue.

Pour essayer les écrans dans le jeu sans release, compilez avec `set CL=-DVP_UPDATE_FAKE` avant `build.bat`. Cette version fait comme si deux mods avaient une mise à jour, et l'installation dure cinq secondes, avec une réussite et un échec. Supprimez `hexabyss-update.ini` pour revoir la page après avoir choisi Plus tard ou après la proposition d'étoile.
