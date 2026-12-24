#pragma once
#include <windows.h>

namespace vp::loading_cover {
// Called by the loop on every pass, from before the game's image is found (see README.md in this folder). `game` is the game's window, or null.
void tick(HWND game, ULONGLONG now);
bool done();   // the cover has come and gone (or is off), so there is nothing more to call
}
