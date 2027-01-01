# skip-start

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · **Français** · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Le jeu s'ouvre sur un écran sombre avec deux invites en bas (le choix du compte et « Player ») et ne fait rien tant que le joueur n'appuie pas sur un bouton. Cette fonction appuie sur le bouton à sa place.

Cette fonction démarre une fois la page de mise à jour fermée. Elle utilise `shared/gamestart.cpp` pour vérifier le HUD de l'écran titre, le focus de la fenêtre et l'état de pause. Le jeu ignore les entrées pendant les premières secondes, elle réessaie donc toutes les demi-secondes tant que l'écran titre est affiché, jusqu'à 120 tentatives. Le pointeur reste masqué sur cet écran.

Quand la table des commandes du launcher est disponible et qu'une manette est connectée, `inputblock::press` ajoute A à la lecture de la manette pour que le jeu démarre en mode manette. Sinon, la fonction utilise `SendInput` pour appuyer sur Maj. Sur les launchers natifs avec TrueKeys chargé, elle appuie plutôt sur Entrée. Les affectations de menu standard de TrueKeys associent Entrée et le clic gauche à Espace, qui accepte le profil. Une affectation personnalisée d'Entrée peut changer ce comportement.

La voie clavier vérifie que la fenêtre du jeu est toujours au premier plan avant d'envoyer une touche. Entrée attend que l'utilisateur relâche Entrée, Alt, Ctrl, Maj et les touches Windows pour ne pas déclencher de raccourci.

Un launcher qui fabrique son propre programme Windows à partir du jeu peut passer cet écran tout seul, avant qu'un joueur ait une manette, et le jeu peut alors annoncer que la manette est déconnectée. La DLL désactive cela à son chargement (`src/main.cpp`), si bien que seule cette fonction passe l'écran. Le premier chargement plus rapide de ce launcher est désactivé en même temps.

Les invites du jeu suivent le périphérique trouvé par `shared/devices.cpp` : `shared/input.cpp` l'écrit, clavier, Xbox ou PlayStation, dans l'octet où le launcher garde le dernier type d'entrée (`shared/lastinput.cpp`, trouvé à l'exécution par son motif de code). Si l'octet n'est pas trouvé, le journal le dit.
