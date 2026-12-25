# Support

**English** · [Português (Brasil)](docs/translations/pt-BR/SUPPORT.md) · [Português (Portugal)](docs/translations/pt-PT/SUPPORT.md) · [Español (España)](docs/translations/es-ES/SUPPORT.md) · [Español (México)](docs/translations/es-MX/SUPPORT.md) · [Français](docs/translations/fr-FR/SUPPORT.md) · [Deutsch](docs/translations/de-DE/SUPPORT.md) · [Italiano](docs/translations/it-IT/SUPPORT.md) · [Polski](docs/translations/pl-PL/SUPPORT.md) · [Русский](docs/translations/ru-RU/SUPPORT.md) · [한국어](docs/translations/ko-KR/SUPPORT.md) · [简体中文](docs/translations/zh-CN/SUPPORT.md) · [繁體中文](docs/translations/zh-TW/SUPPORT.md)

## Something does not work

1. Check that `VicePatch.dll` is in the `mods` folder (in the launcher: **Mods > Open folder**) and that you started the game after copying it.
2. In the launcher, look at **Mods** and **Console**. The mod should show as loaded.
3. Open `VicePatch.log`, next to the DLL. It says which game build it found and what state the pause menu was in. If the build is not recognised, the DLL does nothing on purpose.
4. Close the game before replacing the DLL. Windows keeps the file locked while the game runs.
5. If the game crashes, does not start, or something looks wrong, try once with only Vice Patch: take every other mod out of the `mods` folder (move them somewhere else), leave `VicePatch.dll`, and start the game. If it works, put the other mods back one at a time, starting the game each time, until the problem returns. The last one you added is the one that does not get along with Vice Patch.

## Still stuck

Open a [bug report](https://github.com/HexAbyss/vice-patch/issues/new/choose) and attach `VicePatch.log`, your launcher version and your Vice Patch version. Say which other mods you run, and whether the problem still happens with only Vice Patch in the `mods` folder (step 5 above). If you found the mod it does not get along with, name it: that is what lets it be fixed for everyone.

## Other questions

Questions about what this patch fixes or how it builds go to the [issues](https://github.com/HexAbyss/vice-patch/issues).
