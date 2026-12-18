// What the exit feature draws over the game: our pause menu row, in a transparent window that never takes focus.
// The question that follows is shared/question.h.
#pragma once
#include <windows.h>
#include "strings.h"

namespace vp::exit_game::overlay {
bool init();   // creates the windows on the calling thread

// Our two rows under the game's last one, Mods and then Exit; `lit` is the one drawn selected (the game's white bar), -1 for none.
void listShow(HWND game, const strings::Text& text, int lit);
void listHide();
int rowAt(HWND game, POINT screen);   // 0 when the point is over the Mods row, 1 over the Exit row, else -1 (the list takes no input itself)
}
