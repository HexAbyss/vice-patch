# Ajouter une ligne au menu pause

[English](../../PAUSE-MENU-ROWS.md) · [Português (Brasil)](../pt-BR/PAUSE-MENU-ROWS.md) · [Português (Portugal)](../pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](../es-MX/PAUSE-MENU-ROWS.md) · **Français** · [Deutsch](../de-DE/PAUSE-MENU-ROWS.md) · [Italiano](../it-IT/PAUSE-MENU-ROWS.md) · [Polski](../pl-PL/PAUSE-MENU-ROWS.md) · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

N'importe quel mod peut ajouter une ligne à la liste de pause du jeu, et chacun est écrit sans connaître les autres. Le jeu ne les coordonne pas, des lignes qui marchent seules peuvent donc casser ensemble : un libellé tombe sur la mauvaise ligne, deux lignes s'allument à la fois, un clic ouvre l'écran d'un autre mod. Vice Patch ajoute ses lignes (Mods et Quitter le jeu) comme le décrit cette page, et elles restent justes quand d'autres mods ajoutent des lignes avant ou après. Si chaque mod suit les mêmes règles, des mods qui n'ont jamais entendu parler l'un de l'autre restent compatibles.

Les adresses et décalages de cette version du jeu sont dans [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), qui est aussi l'exemple qui fonctionne.

## Comment le jeu construit la liste

À chaque ouverture du menu pause, le jeu lit une description de mise en page : six lignes (de Carte à Paramètres), chacune avec ses propres enfants, et un panneau empilé masqué en dernier. Une fonction d'analyse lit la description, puis les widgets sont attachés un instant plus tard. La liste contient un widget de ligne pour chaque ligne de la description.

On ajoute une ligne en copiant la description de la ligne Paramètres avec la fonction de copie du jeu et en liant la copie dans la description avant que l'analyseur la lise. Le jeu construit, place et anime alors la copie comme ses propres lignes. Une copie commence avec trois choses qui appartiennent à Paramètres et doivent changer : un nom, un libellé et une icône.

## Règles

1. Liez la copie après la dernière ligne, avant le panneau empilé. Une place fixe comme « la septième ligne » est celle où tous les autres mods mettent aussi la leur. Pour la même raison, n'exigez pas que la description ait exactement sept enfants : des lignes d'autres mods peuvent déjà s'y trouver.
2. Donnez à la copie un nom que personne d'autre n'utilise. Le jeu trouve le focus et les commandes d'une ligne par son nom, et les copies d'une même description commencent avec le même nom. Avec deux noms égaux, les deux lignes s'allument ensemble. Le nom est un texte dans un tampon qui appartient à la copie, remplacez donc ses deux derniers caractères par `~` et une lettre qu'aucune autre ligne de la description n'utilise. Lisez d'abord leurs noms. Un chiffre comme `~1` est le premier choix de beaucoup de mods, évitez donc les chiffres.
3. Donnez à la ligne un libellé à vous. Le libellé est un hash que le jeu cherche dans ses tables de textes. Choisissez un hash absent de celles du jeu et répondez-y dans le hook de recherche de texte (Vice Patch utilise `0x56504D00` plus un numéro d'emplacement). Ce libellé est aussi l'identité de la ligne : à partir de là, la ligne est celle qui l'affiche.
4. Trouvez votre ligne par ce qu'elle est, pas par sa place. La liste ne suit pas toujours la description ligne à ligne, car d'autres mods peuvent ajouter des widgets directement à la liste après son attachement. Une copie fraîchement attachée affiche encore le libellé Paramètres, et la ligne Paramètres du jeu la précède. Les lignes ajoutées sont donc les dernières qui affichent encore le libellé Paramètres. Une fois étiquetée, reconnaissez la ligne par son libellé.
5. Posez le libellé et l'icône après le retour de la fonction d'attachement d'origine. Les hooks installés avant le vôtre ont alors déjà fait leur travail, et ce qu'ils mettent sur votre ligne ne reste pas.
6. Ne prenez la validation que sur votre ligne. Dans le hook de commandes, vérifiez par son libellé que la ligne sélectionnée est la vôtre et laissez passer toute autre commande sans y toucher. Lisez la ligne sélectionnée dans la mémoire du jeu (voir `pausemenu::selectedRow()`), pas d'après la position du pointeur.
7. Ne touchez pas aux lignes que vous n'avez pas ajoutées. Aucun libellé, icône, nom ou action sur une ligne qui n'est pas la vôtre.
8. Posez vos hooks en pensant aux autres mods. Les mods démarrent ensemble et détournent les mêmes fonctions. Quand la fonction commence déjà par un saut, chaînez-vous dessus : votre hook appelle comme original ce que ce saut atteint. Lisez les 8 premiers octets une fois, construisez le trampoline à partir de cette copie et n'écrivez le saut que si les octets sont toujours les mêmes (un compare-and-swap) ; sinon, recommencez à partir de ce qui s'y trouve. `hook::installOrChain` le fait.
9. Si une vérification échoue, ne changez rien. Quand les octets ne sont pas ceux attendus, ou que la liste ou les lignes sont introuvables, le menu pause reste tel que le jeu le fait.

## Ce qui reste hors de portée

Un mod qui choisit sa ligne par une place fixe ou réutilise un nom peut casser les lignes des mods qui font de même. Suivre ces règles garde votre ligne juste en leur compagnie ; cela ne peut pas réparer les leurs.

## Vérifier une ligne

Lancez le jeu avec votre mod et un ou plusieurs mods qui ajoutent des lignes. L'ordre dans lequel les mods posent leurs hooks change d'un lancement à l'autre, lancez-le donc plusieurs fois. Vérifiez ensuite, au clavier, à la souris et à la manette :

- chaque ligne montre son texte et son icône ;
- une seule barre de surbrillance s'allume à la fois, et les flèches passent par toutes les lignes ;
- chaque ligne ouvre son propre écran, et la ligne Paramètres ouvre les Paramètres ;
- le journal de votre mod montre les hooks installés et aucune erreur.
