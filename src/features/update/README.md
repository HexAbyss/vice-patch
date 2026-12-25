# update

**English** · [Português (Brasil)](docs/README.pt-BR.md) · [Português (Portugal)](docs/README.pt-PT.md) · [Español (España)](docs/README.es-ES.md) · [Español (México)](docs/README.es-MX.md) · [Français](docs/README.fr-FR.md) · [Deutsch](docs/README.de-DE.md) · [Italiano](docs/README.it-IT.md) · [Polski](docs/README.pl-PL.md) · [Русский](docs/README.ru-RU.md) · [한국어](docs/README.ko-KR.md) · [简体中文](docs/README.zh-CN.md) · [繁體中文](docs/README.zh-TW.md)

Offers a newer release on a full-screen page, installs it and shows how it went. The checking, the downloading and the replacing of files are in `src/shared/update/`; how it all works is in [docs/UPDATING.md](../../../docs/UPDATING.md).

## When it appears

The game's startup has two blocks (`Feature::first`, run by `main.cpp`). The first begins when the game has started (`shared/gamestart.cpp`: the HUD component of the game's opening shows) and holds the updater (and the pad cursor, which only hides the pointer): it checks for a release and, if there is one, shows the page over the title screen. The second block, which is every other feature (skip-start, Exit game), begins only when the first is done: no update, the player chose Later or Keep playing, or the update finished. If the player closes the game, nothing else runs.

The order matters because the game loads twice. The first load is the one the page appears over. The second one, after the title screen is passed, covers any window of ours that is still up, whatever it is. So nothing may pass the title screen while the page is open, and the page is gone before skip-start presses its button.

If the player turned the check off (`updates=0` in the mod's own section of `hexabyss-update.ini`, `[Vice Patch]` with the filters, which the Mods page writes), `update::checksOff` says so before anything else: `prefetch` makes no request and `start` starts no check, so the first block ends at once.

The check itself starts earlier than that: when the DLL loads, `update::prefetch` fetches the mod's own manifest in the background. The game takes several seconds to load, so by the time the first block begins the answer is ready and the block only waits for its one second pause (the other mods that carry the module register in that time). If the early fetch got no valid answer (no network yet), the check fetches again.

The second block does not wait longer than 15 seconds for a check that has not answered (no network, a slow GitHub): the page is skipped for that session and the game goes on.

## The page

A sunset with palm silhouettes, drawn in code from two masks (`src/shared/palms_data.cpp`), laid out like the game's save screen: the title at the top left, the mods on the left, the selected mod's details and release notes on the right, the prompts at the bottom right. It is a transparent window over the game's whole window that never takes focus, and it keeps the game's input hidden while it is up.

The sky takes a few hundred milliseconds to draw, so it is drawn once per window size and copied afterwards. If any window ends up above the page, it puts itself back on top and logs it.

Steps:

1. **Ask:** one row per mod with the installed and the new version. Confirm updates; back means later (not again for a day).
2. **Updating:** while a mod installs, its row shows the share that has arrived and a bar along its bottom; a mod waiting for its turn has a hollow ring; a mod that is done has a teal check and one that failed an orange exclamation mark. The details on the right say the same in words. The selection can move between mods at any time. Back hides the page and the update goes on.
3. **Result:** "restart the game to finish", or that nothing was changed. Close game ends the game (ending the process as soon as its window is gone, or after 10 seconds), keep playing hides the page. After an update that worked, a third prompt offers to open the repository in the browser to star it. It is offered once per mod: `star=1` in the mod's section of `hexabyss-update.ini` stops it coming back.

## Language

The page starts in the game's language (the launcher's setting, else the Windows one, else what the pause menu shows) and the player can change it with a strip of tabs at the bottom left, in the style of the game's tab bars: left and right arrows, LB and RB (L1 and R1 on PlayStation), or a click on a tab or on the caps at the ends. It has the 13 languages the launcher offers. The choice is saved as `language=` in `hexabyss-update.ini` and is meant for the mods' own screens; the Exit game row keeps following the game's language.

The page's texts are in `strings.cpp` (the translations are this project's). The release notes come from the manifest, one text per language when the maintainer gives them. Each line may start with `[new]`, `[better]`, `[fix]` or `[thanks]`; the page groups the lines under those titles (the titles are in `strings.cpp`), in that order, and skips the empty groups. See docs/UPDATING.md.

`config.h` holds the name, the repository, the version and the public key. If the DLL is not called `VicePatch.dll`, updates stay off.
