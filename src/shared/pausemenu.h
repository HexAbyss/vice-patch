// Turns the game's own selected look of a pause menu row off and on again, so another row of ours can be the lit one.
#pragma once

namespace vp::pausemenu {
bool listVisible();       // the game's main pause list is on screen (a few reads, safe to ask on every tick); false in a submenu
bool alive();             // the last list found still stands in memory (hidden or not); false once the game frees it
bool known();             // a search has found where the list is kept
void explain();           // logs why the list is not found, for a diagnosis
void search();            // looks for the list on a worker thread (a few seconds at most), once at a time; listVisible() then finds it
bool deselect(int row);   // row 0-5 will show as a plain row on the next pad read; false when the pause list was not found
void restore();           // gives the row its selected look back; returns once the game has done it
int selectedRow();        // the row whose highlight style key differs from the others, 0-5 the game's and then ours; -1 if unclear
}
