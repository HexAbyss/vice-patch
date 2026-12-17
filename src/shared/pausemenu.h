// Turns the game's own selected look of a pause menu row off and on again, so another row of ours can be the lit one.
#pragma once

namespace vp::pausemenu {
void prepare();           // finds the pause list ahead of time, so deselect() answers at once
bool deselect(int row);   // row 0-5 will show as a plain row on the next pad read; false when the pause list was not found
void restore();           // gives the row its selected look back; returns once the game has done it
}
