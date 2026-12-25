# filters

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · [Español (México)](README.es-MX.md) · **Français** · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Retire les filtres d'écran du jeu : le vignettage sombre, la teinte jaune-vert, le grain de film, les effets d'objectif (franges de couleur et distorsion) et le mirage de chaleur. Chacun conserve une part du filtre du jeu, de 0 (désactivé) à 100 (celui du jeu, par défaut).

- Le timecycle du jeu donne à chaque image un tableau de floats et applique ses modificateurs par-dessus. Un hook sur cette mise à jour exécute le code du jeu, puis maintient chaque valeur d'un filtre à sa valeur neutre, ou à la valeur neutre plus la part conservée de ce que le jeu a donné (`filters.cpp`). Un filtre seulement atténué suit donc toujours la météo.
- Les valeurs sont trouvées par le hash joaat de leurs noms dans la table de noms du jeu (26 valeurs dans 5 filtres). Les valeurs de chaque filtre sont listées dans `kVars`.
- Les adresses sont celles de la version prise en charge ; les premiers octets de la fonction sont vérifiés avant la pose du hook, et le hook n'est pas installé tant que la table de noms est vide. Sans correspondance, les filtres ne font rien. Une fonction sur laquelle un autre mod a déjà posé un hook convient aussi : celui des filtres passe devant, et les deux s'exécutent.
- Les choix sont conservés dans la section `[Vice Patch]` de `hexabyss-update.ini` : `vignette`, `colourFilter`, `filmGrain`, `lensEffects` et `heatHaze`, chacun un nombre de 0 à 100. Chacun a une note après sa valeur qui dit ce qu'il fait, le fichier peut donc être modifié à la main : changez le nombre et relancez le jeu, ou utilisez les curseurs de la page Mods.
