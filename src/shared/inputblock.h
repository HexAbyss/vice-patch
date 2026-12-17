// Keeps pad and keyboard input from the game while one of our own panels has it. The game reads its input through
// Vodka's GameInput objects, so this swaps three entries in the table those objects share (see inputblock.cpp).
#pragma once

namespace vp::inputblock {
void install(bool keepTrying = false);   // finds the table and swaps the entries; cheap to call every tick, does nothing once installed. It gives up after 3 tries, or 15 with keepTrying
void report();         // logs what the hooks saw since the last report (a diagnostic, while a panel is up)
void onGameRead(void (*fn)());   // fn runs on the thread that reads the pad, each time the game reads it
void maskMove(bool up, bool down);   // while on, the game sees no "up" and/or no "down" (D-pad, left stick, arrows, W and S)
void press(unsigned buttons);   // adds these pad buttons (Vodka's bits, A is 0x4) to what the game reads, until press(0)
void release();          // ends set(true) at once, so what is held reaches the game as a fresh press
void heartbeat();      // the loop calls this every tick; if it stops for a moment (a stall), the block lifts itself
void hold(bool on);    // a screen or question is up: no input reaches the game until every hold(true) has a hold(false); release() does not end it
void set(bool on);     // while on, the game sees no pad and no keyboard input
}
