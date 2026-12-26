# Adding a row to the pause menu

**English** · [Português (Brasil)](translations/pt-BR/PAUSE-MENU-ROWS.md) · [Português (Portugal)](translations/pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](translations/es-ES/PAUSE-MENU-ROWS.md) · [Español (México)](translations/es-MX/PAUSE-MENU-ROWS.md) · [Français](translations/fr-FR/PAUSE-MENU-ROWS.md) · [Deutsch](translations/de-DE/PAUSE-MENU-ROWS.md) · [Italiano](translations/it-IT/PAUSE-MENU-ROWS.md) · [Polski](translations/pl-PL/PAUSE-MENU-ROWS.md) · [Русский](translations/ru-RU/PAUSE-MENU-ROWS.md) · [한국어](translations/ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](translations/zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](translations/zh-TW/PAUSE-MENU-ROWS.md)

Any mod can add a row to the game's pause list, and each one is written without knowing the others. The game does not coordinate them, so rows that work alone can break together: a label lands on the wrong row, two rows light up at once, a click opens another mod's screen. Vice Patch adds its own rows (Mods and Exit game) the way this page describes, and they stay right when other mods add rows before or after them. If every mod follows the same rules, mods that never heard of each other stay compatible.

The addresses and offsets of this game build are in [`src/shared/pausehook.cpp`](../src/shared/pausehook.cpp), which is also the working example.

## How the game builds the list

Each time the pause menu opens, the game reads a layout source: six rows (Map to Settings), each with children of its own, and a hidden stack panel last. A parser function reads the source, and a moment later the widgets are attached. The list holds one widget row for each row of the source.

The parser also sees shop panels with the same shape. Check that the parent is a stack panel and that the sixth child's internal name is `PREFAB_List_Item_Settings` before requesting or copying rows. In a shop that child can hold the description and counter. By the time the widgets have labels to check, any copies are already in the layout.

A row is added by copying the Settings row's source with the game's own copy function and linking the copy into the source before the parser reads it. The game then builds, places and animates the copy like its own rows. A copy starts with three things that belong to Settings and have to change: a name, a label and an icon.

## Rules

1. Link the copy after the last row, before the stack panel. A fixed place such as "the seventh row" is where every other mod puts its row too. For the same reason, do not require the source to have exactly seven children: rows of other mods may already be there.
2. Give the copy a name nobody else uses. The game finds a row's focus and commands by its name, and copies of one source start with the same name. With two equal names, both rows light up together. The name is text in a buffer the copy owns, so overwrite its last two characters with `~` and a letter that none of the other rows of the source uses. Read their names first. A digit such as `~1` is the first choice of many mods, so avoid digits.
3. Give the row a label of your own. The label is a hash the game looks up in its text tables. Pick a hash outside the game's and answer it in the text lookup hook (Vice Patch uses `0x56504D00` plus a slot number). That label is also the row's identity: from then on the row is the one that shows it.
4. Find your row by what it is, not by where it stands. The list is not always the source row for row, because other mods can add widgets straight to the list after it is attached. A freshly attached copy still shows the Settings label, and the game's own Settings row comes before it. So the added rows are the last ones that still show the Settings label. Once labelled, recognize the row by its own label.
5. Set the label and the icon after the original attach function returns. Hooks installed before yours then have already done their work, and what they put on your row does not stay.
6. Take Accept only on your row. In the command hook, check that the selected row is yours by its label, and pass every other command on untouched. Read the selected row from the game's memory (see `pausemenu::selectedRow()`), not from where the pointer is.
7. Leave rows you did not add alone. No label, icon, name or action on a row that is not yours.
8. Hook with other mods in mind. Mods start together and hook the same functions. When the function already begins with a jump, chain onto it: your hook calls what that jump reaches as the original. Read the first 8 bytes once, build the trampoline from that copy, and write the jump only if the bytes are still the same (a compare-and-swap); if not, start again from what is there. `hook::installOrChain` does this.
9. If a check fails, change nothing. When the bytes are not the expected ones, or the list or the rows are not found, the pause menu is left as the game makes it.

## What is still out of reach

A mod that picks its row by a fixed place or reuses a name can break the rows of mods that do the same. Following these rules keeps your own row right in that company; it cannot repair theirs.

## Checking a row

Start the game with your mod and one or more mods that add rows. The order in which mods install their hooks changes from run to run, so start it a few times. Then check, with the keyboard, the mouse and a pad:

- every row shows its own text and icon;
- one highlight bar lights at a time, and the arrows pass through all the rows;
- every row opens its own screen, and the Settings row opens Settings;
- the log of your mod shows the hooks installed and no fault.
