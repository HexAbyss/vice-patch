// What the exit feature draws over the game: our pause menu row and the confirmation panel, each in a transparent
// window that never takes focus.
#pragma once
#include <windows.h>
#include "shared/input.h"
#include "strings.h"

namespace vp::exit_game::overlay {
bool init();   // creates the windows on the calling thread

// Our row under the game's last one, drawn selected (the game's white bar) or plain.
void listShow(HWND game, const strings::Text& text, bool selected);
void listHide();
bool rowContains(HWND game, POINT screen);   // the point is over our row (the list takes no input itself)

// The confirmation panel, in the style of the game's own save and load questions.
void dialogShow(HWND game, const strings::Text& text, Device device);
void dialogHide();
int dialogClick();   // 0 nothing, 1 the yes prompt, 2 the no prompt; once per click
}
