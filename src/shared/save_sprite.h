#pragma once
#include <windows.h>
#include "shared/save_art.h"
namespace vp::save_sprite {
// Coordinates are in screen pixels. Each sprite is a small non-activating
// window, so animation never redraws the full-screen dialog.
struct Sprite {
    HWND hwnd = nullptr;
    int x = 0, y = 0, w = 0, h = 0;
    int frame = -1;
    int alpha = 255;
    bool shown = false;
    bool bright = false;   // drawn brighter (the corner circle)
};
void show(Sprite& sprite, HWND game, save_art::Art art, int x, int y, int w, int h, ULONGLONG now, int alpha = 255);
void hide(Sprite& sprite);
// A 2x2 pixel window that is practically invisible and stays over the game for good, so the game's presentation never switches when the
// real overlays come and go (that switch showed as a brief alt-tab when Save and exit was clicked).
}
