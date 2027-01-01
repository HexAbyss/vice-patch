# Fonctions

[English](../../FEATURES.md) · [Português (Brasil)](../pt-BR/FEATURES.md) · [Português (Portugal)](../pt-PT/FEATURES.md) · [Español (España)](../es-ES/FEATURES.md) · [Español (México)](../es-MX/FEATURES.md) · **Français** · [Deutsch](../de-DE/FEATURES.md) · [Italiano](../it-IT/FEATURES.md) · [Polski](../pl-PL/FEATURES.md) · [Русский](../ru-RU/FEATURES.md) · [한국어](../ko-KR/FEATURES.md) · [简体中文](../zh-CN/FEATURES.md) · [繁體中文](../zh-TW/FEATURES.md)

Tout ce que fait Vice Patch, une section par fonction. Chaque fonction a aussi un README dans son dossier sous `src/features/` avec le détail de son fonctionnement.

| Fonction | Ce qu'elle fait |
|---|---|
| [Quitter le jeu](#quitter-le-jeu) | une ligne « Quitter le jeu » à la fin du menu pause |
| [Page Mods](#page-mods) | une ligne « Mods » au-dessus de Quitter et une page avec les réglages de chaque mod |
| [Filtres d'écran](#filtres-décran) | retire le vignettage, la teinte, le grain, les effets d'objectif et le mirage de chaleur du jeu |
| [Passer l'ouverture](#passer-louverture) | passe tout seul l'écran titre sombre |
| [Pointeur à la manette](#pointeur-à-la-manette) | masque le pointeur de la souris pendant qu'une manette est utilisée |
| [Vibrations](#vibrations) | la manette répond à ce que vous faites sur les écrans de Vice Patch |

Le mod lit la langue réglée dans le jeu, la ligne Quitter le jeu et son écran de sortie la suivent donc. Si ce réglage ne peut pas être lu, la langue est déduite des mots du menu pause.

## Quitter le jeu

Le menu pause n'offre aucun moyen de quitter le jeu. Cette fonction ajoute une ligne à la fin de la liste, après Mods.

- Sélectionnez-la en descendant depuis Mods ou en montant depuis Carte, avec la croix, le stick ou les flèches. Un clic marche aussi.
- La surbrillance du jeu quitte la ligne où elle était, une seule ligne paraît donc sélectionnée.
- Valider ouvre l'alerte plein écran du jeu, avec « Sauvegarder et quitter », « Annuler » et « Quitter sans sauvegarder ». La dernière doit être maintenue, un simple appui ne fait donc rien. Annuler revient au menu pause, et quitter ferme la fenêtre du jeu comme son bouton de fermeture.
- « Sauvegarder et quitter » ne ferme le jeu qu'après vérification de la nouvelle sauvegarde sur le disque ; quand aucun dossier de sauvegarde n'est trouvé, une fois que le jeu a fini de sauvegarder. Si la sauvegarde n'est pas confirmée, le jeu reste ouvert et l'écran propose de réessayer, d'annuler ou de quitter sans sauvegarder.
- Quand l'écran du jeu ne peut pas être utilisé, Vice Patch dessine sa propre question à répondre par oui ou non. Ses invites montrent les lettres Xbox, les symboles PlayStation ou les touches, selon ce que vous avez utilisé en dernier, et tant qu'elle est affichée le jeu ne reçoit aucune commande.

Détails : [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.fr-FR.md).

## Passer l'ouverture

Le jeu s'ouvre sur un écran sombre et attend un bouton. Le patch sait par la mémoire du jeu que cette ouverture est affichée et appuie sur le bouton à votre place, d'abord à la manette, avec une touche en secours : Maj, ou Entrée sur les launchers natifs avec TrueKeys. Ensuite, le jeu montre les invites du périphérique que vous avez (manette PlayStation ou Xbox).

Détails : [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.fr-FR.md).

## Pointeur à la manette

Le pointeur de la souris reste à l'écran pendant que vous jouez à la manette. Il est masqué à la première action à la manette et revient à la première action au clavier ou à la souris. Il reste aussi masqué sur l'écran titre, quel que soit le périphérique.

Détails : [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.fr-FR.md).

## Page Mods

Une ligne « Mods » se trouve au-dessus de « Quitter le jeu » à la fin du menu pause. La valider (ou cliquer dessus) ouvre l'écran Paramètres du jeu avec un seul onglet, Vice Patch : les filtres d'écran et, en dessous, « Vérifier au démarrage » (Mises à jour).

- Le jeu dessine et pilote cet écran comme le reste des Paramètres, avec la note de la ligne sélectionnée et les invites des boutons. Les textes sont dans la langue du jeu.
- Le bouton du jeu qui rétablit la valeur par défaut remet la ligne sélectionnée, et celui qui rétablit tout remet toutes les lignes : les filtres à 10 (ceux du jeu) et la vérification des mises à jour activée. Les réglages du jeu ne sont pas touchés.
- Les choix sont enregistrés aussitôt dans `hexabyss-update.ini`, qui explique chacun en commentaires si vous préférez le modifier à la main.
- Quand l'écran du jeu ne peut pas servir (par exemple, après une mise à jour du jeu), Vice Patch dessine sa propre page dans le même style, avec les mêmes réglages. Les boutons de tranche ou Q et E y changent de mod, le bouton ou la touche X remet la ligne à sa valeur par défaut, et Retour ferme la page.

Détails : [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.fr-FR.md).

## Filtres d'écran

Le jeu place un vignettage sombre sur les bords et le haut de l'écran, une teinte chaude jaune-vert sur l'image et, dans certains effets, du grain, des franges et une distorsion d'objectif et un mirage de chaleur au-dessus du sol brûlant. Chacun a un curseur dans l'onglet Vice Patch de la page Mods : 0 le retire, 10 garde celui du jeu (par défaut). Le choix est retenu.

Détails : [src/features/filters/README.md](../../../src/features/filters/docs/README.fr-FR.md).

## Vibrations

Quand vous jouez à la manette, les écrans propres à Vice Patch répondent par une brève impulsion de ses moteurs.

- Page Mods, quand c'est le mod qui la dessine : une impulsion à l'ouverture, à chaque changement de ligne, à chaque changement de valeur et au retour. L1 (LB) se sent du côté gauche de la manette, R1 (RB) du côté droit.
- Quitter le jeu : une impulsion quand l'écran de sortie s'ouvre et à chaque choix, et une autre si la sauvegarde n'est pas confirmée.
- Page de mise à jour : une double impulsion quand elle apparaît, une impulsion à chaque choix, et une à la fin qui indique si la mise à jour a réussi.
- Le clavier et la souris ne font jamais vibrer la manette, et aucun réglage ne permet de couper les vibrations.
- Elles sont prévues pour les manettes Xbox, DualSense, DualSense Edge et DualShock 4, en USB ou en Bluetooth. Pour l'instant, elles ont été essayées sur une DualSense en USB.

Détails : [DEVELOPING.md](DEVELOPING.md).
