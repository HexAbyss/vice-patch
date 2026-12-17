# Support

## Something does not work

1. Check that `VicePatch.dll` is in Vodka's `mods` folder (Vodka launcher: **Mods > Open folder**) and that you started the game after copying it.
2. In the Vodka launcher, look at **Mods** and **Console**. The mod should show as loaded.
3. Open `VicePatch.log`, next to the DLL. It says which game build it found and what state the pause menu was in. If the build is not recognised, the DLL does nothing on purpose.
4. Close Vodka before replacing the DLL. Windows keeps the file locked while the game runs.

## Still stuck

Open a [bug report](https://github.com/HexAbyss/vice-patch/issues/new/choose) and attach `VicePatch.log`, your Vodka version and your Vice Patch version.

## Where other questions go

| About | Go to |
|---|---|
| Vodka itself (launcher, crashes, performance, shader cache) | [skuza-oss/vodka](https://github.com/skuza-oss/vodka/issues) |
| What this patch fixes or how it builds | [here](https://github.com/HexAbyss/vice-patch/issues) |

Only Vodka is tested. Help with other emulators is not offered in this repository.
