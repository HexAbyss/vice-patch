// Tells which of the pause menu's entries is selected, from the highlight widget's style key.
#pragma once
#include <windows.h>

namespace vp::exit_game::selection {
constexpr int kRows = 6;   // the pause menu's own entries
int selectedRow(HWND game);   // 0..kRows-1, or -1 when the pause list does not show exactly one highlighted row
}
