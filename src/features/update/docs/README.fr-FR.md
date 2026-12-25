# update

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · **Français** · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Propose une version plus récente sur une page en plein écran, l'installe et montre comment cela s'est passé. La vérification, le téléchargement et le remplacement des fichiers sont dans `src/shared/update/` ; le fonctionnement complet est dans [docs/UPDATING.md](../../../../docs/translations/fr-FR/UPDATING.md).

## Quand elle apparaît

Le démarrage du jeu compte deux blocs (`Feature::first`, lancés par `main.cpp`). Le premier commence quand le jeu a démarré (`shared/gamestart.cpp` : le composant de HUD de l'ouverture du jeu s'affiche) et contient la mise à jour (et pad cursor, qui ne fait que masquer le pointeur) : il cherche une version et, s'il y en a une, affiche la page sur l'écran titre. Le second bloc, c'est-à-dire toutes les autres fonctions (skip-start, Quitter le jeu), ne commence qu'une fois le premier terminé : pas de mise à jour, le joueur a choisi Plus tard ou Continuer à jouer, ou la mise à jour est finie. Si le joueur ferme le jeu, rien d'autre ne tourne.

L'ordre compte parce que le jeu charge deux fois. La page apparaît sur le premier chargement. Le second, une fois l'écran titre passé, recouvre toute fenêtre à nous encore ouverte, quelle qu'elle soit. Rien ne doit donc passer l'écran titre tant que la page est ouverte, et la page a disparu avant que skip-start appuie sur son bouton.

Si le joueur a désactivé la vérification (`updates=0` dans la section du mod de `hexabyss-update.ini`, `[Vice Patch]` avec les filtres, écrite par la page Mods), `update::checksOff` le dit avant tout : `prefetch` n'envoie aucune requête et `start` ne lance aucune vérification, le premier bloc se termine donc aussitôt.

La vérification elle-même commence plus tôt : au chargement de la DLL, `update::prefetch` récupère en arrière-plan le manifeste du mod. Le jeu met plusieurs secondes à charger, la réponse est donc prête quand le premier bloc commence et le bloc n'attend que sa pause d'une seconde (les autres mods qui embarquent le module s'enregistrent pendant ce temps). Si la récupération anticipée n'a pas obtenu de réponse valide (pas encore de réseau), la vérification recommence.

Le second bloc n'attend pas plus de 15 secondes une vérification restée sans réponse (pas de réseau, GitHub lent) : la page est sautée pour cette session et le jeu continue.

## La page

Un coucher de soleil avec des silhouettes de palmiers, dessiné en code à partir de deux masques (`src/shared/palms_data.cpp`), disposé comme l'écran de sauvegarde du jeu : le titre en haut à gauche, les mods à gauche, les détails et les notes de version du mod sélectionné à droite, les invites en bas à droite. C'est une fenêtre transparente sur toute la fenêtre du jeu, qui ne prend jamais le focus et garde les commandes du jeu masquées tant qu'elle est affichée.

Le ciel met quelques centaines de millisecondes à se dessiner, il est donc dessiné une fois par taille de fenêtre puis recopié. Si une fenêtre passe au-dessus de la page, celle-ci revient au premier plan et le journalise.

Étapes :

1. **Demander :** une ligne par mod avec la version installée et la nouvelle. Valider met à jour ; retour veut dire plus tard (pas redemandé pendant un jour).
2. **Mise à jour :** pendant qu'un mod s'installe, sa ligne montre la part déjà arrivée et une barre en bas ; un mod qui attend son tour a un anneau vide ; un mod terminé a une coche bleu-vert et un mod en échec un point d'exclamation orange. Les détails à droite disent la même chose en mots. La sélection peut passer d'un mod à l'autre à tout moment. Retour masque la page et la mise à jour continue.
3. **Résultat :** « redémarrez le jeu pour terminer », ou rien n'a été modifié. Fermer le jeu termine le jeu (le processus est terminé dès que sa fenêtre disparaît, ou après 10 secondes), continuer à jouer masque la page. Après une mise à jour réussie, une troisième invite propose d'ouvrir le dépôt dans le navigateur pour lui mettre une étoile. Elle est proposée une fois par mod : `star=1` dans la section du mod de `hexabyss-update.ini` l'empêche de revenir.

## Langue

La page commence dans la langue du jeu (le réglage du lanceur, sinon celle de Windows, sinon celle du menu pause) et le joueur peut la changer avec une bande d'onglets en bas à gauche, dans le style des barres d'onglets du jeu : flèches gauche et droite, LB et RB (L1 et R1 sur PlayStation), ou un clic sur un onglet ou sur les boutons aux extrémités. Elle propose les 13 langues du launcher. Le choix est enregistré sous `language=` dans `hexabyss-update.ini` et vaut pour les écrans des mods ; la ligne Quitter le jeu continue de suivre la langue du jeu.

Les textes de la page sont dans `strings.cpp` (les traductions sont celles de ce projet). Les notes de version viennent du manifeste, un texte par langue quand le mainteneur les fournit. Chaque ligne peut commencer par `[new]`, `[better]`, `[fix]` ou `[thanks]` ; la page regroupe les lignes sous ces titres (les titres sont dans `strings.cpp`), dans cet ordre, et saute les groupes vides. Voir docs/UPDATING.md.

`config.h` contient le nom, le dépôt, la version et la clé publique. Si la DLL ne s'appelle pas `VicePatch.dll`, les mises à jour restent désactivées.
