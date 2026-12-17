// What the loop hands to each feature, and what a feature has to be.
#pragma once
#include <windows.h>
#include <string>
#include "shared/game.h"
#include "shared/input.h"

namespace vp {
struct Context {
    game::State state;
    bool pauseMenuOpen;          // the game's pause menu is up
    HWND window;                 // the game's window, null if none
    bool focused;                // the game's window is in front
    Device device;               // the kind of input used last
    const std::wstring& locale;  // the game's language, such as "pt-BR"
    ULONGLONG now;               // GetTickCount64()
};

struct Feature {
    const char* name;
    bool (*init)();                 // once, before the first tick; false switches the feature off
    void (*tick)(const Context&);   // about 30 times a second, once the game is found
};
}  // namespace vp
