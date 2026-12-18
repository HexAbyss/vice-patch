# Support

## Something does not work

1. Check that `VicePatch.dll` is in Vodka's `mods` folder (Vodka launcher: **Mods > Open folder**) and that you started the game after copying it.
2. In the Vodka launcher, look at **Mods** and **Console**. The mod should show as loaded.
3. Open `VicePatch.log`, next to the DLL. It says which game build it found and what state the pause menu was in. If the build is not recognised, the DLL does nothing on purpose.
4. Close Vodka before replacing the DLL. Windows keeps the file locked while the game runs.
5. If the game crashes, does not start, or something looks wrong, try once with only Vice Patch: take every other mod out of the `mods` folder (move them somewhere else), leave `VicePatch.dll`, and start the game. If it works, put the other mods back one at a time, starting the game each time, until the problem returns. The last one you added is the one that does not get along with Vice Patch.

## Still stuck

Open a [bug report](https://github.com/HexAbyss/vice-patch/issues/new/choose) and attach `VicePatch.log`, your Vodka version and your Vice Patch version. Say which other mods you run, and whether the problem still happens with only Vice Patch in the `mods` folder (step 5 above). If you found the mod it does not get along with, name it: that is what lets it be fixed for everyone.

## Where other questions go

| About | Go to |
|---|---|
| Vodka itself (launcher, crashes, performance, shader cache) | [skuza-oss/vodka](https://github.com/skuza-oss/vodka/issues) |
| What this patch fixes or how it builds | [here](https://github.com/HexAbyss/vice-patch/issues) |

Only Vodka is tested. Help with other emulators is not offered in this repository.
