# VISE pause-row shim

A small VISE plugin (`plugins/*.asi`) that lets VicePatch keep its pause-menu
rows when VISE hosts the pause list.

## Why

VicePatch's native rows are copies of the game's Settings row injected into
the layout source. When another mod registers VISE `pause_menu` entries, VISE
clones row widgets at build time and one of ours is displaced — every row then
keeps the Settings label and Accept routes to Settings (vice-patch#55, #56).

With this shim loaded, VicePatch skips its own injection entirely: the shim
registers "Mods" and "Exit game" through the host's `pause_menu` capability and
forwards selections into `VicePatch.dll` exports, while VicePatch gives the
rows the game's own icons when it sees the list built.

## Install

Build `vicepatch-vise.asi` and drop it in VISE's `plugins/` folder next to
`VicePatch.dll` in `mods/`. Without VISE (or without this plugin) VicePatch
behaves exactly as before.

## Build

```
cl /O2 /EHsc /MT /utf-8 /std:c++17 /LD vise-shim\vicepatch_vise.cpp /Fe:vicepatch-vise.asi
```

`vise.h` is VISE's public C ABI header (ABI 1.5).
