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

La langue du jeu est lue dans le texte de son menu pause, la ligne Quitter le jeu et sa question suivent donc la langue réglée dans le jeu.

## Quitter le jeu

Le menu pause n'offre aucun moyen de quitter le jeu. Cette fonction ajoute une ligne à la fin de la liste, après Mods.

- Sélectionnez-la en descendant depuis Mods ou en montant depuis Carte, avec la croix, le stick ou les flèches. Un clic marche aussi.
- La surbrillance du jeu quitte la ligne où elle était, une seule ligne paraît donc sélectionnée.
- Valider ouvre une question dans le style des questions de sauvegarde et de chargement du jeu. Oui ferme la fenêtre du jeu comme son bouton de fermeture ; Non revient au menu.
- Les invites montrent les lettres Xbox, les symboles PlayStation ou les touches, selon ce que vous avez utilisé en dernier.
- Tant que la question est affichée, le jeu ne reçoit aucune commande, répondre n'actionne donc pas aussi un bouton du menu.

Détails : [src/features/exit-game/README.md](../../../src/features/exit-game/docs/README.fr-FR.md).

## Passer l'ouverture

Le jeu s'ouvre sur un écran sombre et attend un bouton. Le patch sait par la mémoire du jeu que cette ouverture est affichée et appuie sur le bouton à votre place, d'abord à la manette, avec Maj en secours. Ensuite, le jeu montre les invites du périphérique que vous avez (manette PlayStation ou Xbox).

Détails : [src/features/skip-start/README.md](../../../src/features/skip-start/docs/README.fr-FR.md).

## Pointeur à la manette

Le pointeur de la souris reste à l'écran pendant que vous jouez à la manette. Il est masqué à la première action à la manette et revient à la première action au clavier ou à la souris. Il reste aussi masqué sur l'écran titre, quel que soit le périphérique.

Détails : [src/features/pad-cursor/README.md](../../../src/features/pad-cursor/docs/README.fr-FR.md).

## Page Mods

Une ligne « Mods » se trouve au-dessus de « Quitter le jeu » à la fin du menu pause. La valider (ou cliquer dessus) ouvre une page faite comme la page Paramètres du jeu : les mods sont les onglets en haut, les réglages du mod sélectionné sont les lignes à gauche et une note sur la ligne sélectionnée est à droite.

- Haut et bas changent de ligne, gauche et droite changent une valeur (maintenus, ils se répètent), les boutons de tranche ou Q et E changent de mod, le bouton ou la touche X remet la ligne à sa valeur par défaut, et Retour ferme la page.
- Tout est aussi cliquable. La page a des curseurs, des interrupteurs, des choix et des boutons radio, dans le style du jeu.
- L'onglet de Vice Patch contient les filtres d'écran et, en dessous, « Vérifier au démarrage » (Mises à jour). Les choix sont conservés dans `hexabyss-update.ini`, qui explique chacun en commentaires si vous préférez le modifier à la main.
- La page est dans la langue du jeu et recouvre le menu pause tant qu'elle est ouverte ; le jeu ne reçoit aucune commande pendant ce temps.

Détails : [src/features/mods-menu/README.md](../../../src/features/mods-menu/docs/README.fr-FR.md).

## Filtres d'écran

Le jeu place un vignettage sombre sur les bords et le haut de l'écran, une teinte chaude jaune-vert sur l'image et, dans certains effets, du grain, des franges et une distorsion d'objectif et un mirage de chaleur au-dessus du sol brûlant. Chacun a un curseur dans l'onglet Vice Patch de la page Mods : 0 le retire, 10 garde celui du jeu (par défaut). Le choix est retenu.

Détails : [src/features/filters/README.md](../../../src/features/filters/docs/README.fr-FR.md).
