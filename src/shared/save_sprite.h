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
    bool shown = false;
};
void show(Sprite& sprite, HWND game, save_art::Art art, int x, int y, int w, int h, ULONGLONG now);
void hide(Sprite& sprite);
}
