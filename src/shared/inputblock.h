// Keeps pad and keyboard input from the game while one of our own panels has it. The game reads its input through
// The launcher's GameInput objects, so this swaps three entries in the table those objects share (see inputblock.cpp).
#pragma once
#include <windows.h>
#include <cstdint>

namespace vp::inputblock {
void install(bool keepTrying = false);   // finds the table and swaps the entries; cheap to call every tick, does nothing once installed. It gives up after 3 tries, or 15 with keepTrying
void report();         // logs what the hooks saw since the last report (a diagnostic, while a panel is up)
// What the game itself last read from the pad, as it was before anything of ours changed it (GameInput's bits: A 0x4, B 0x8, X 0x10,
// UP 0x40, DOWN 0x80, LEFT 0x100, RIGHT 0x200, LB 0x400, RB 0x800, R3 0x2000; sticks -1..1, up-positive). It is the one source that
// holds for every pad, including a PlayStation pad that the launcher reads straight from HID and shows neither to XInput nor to SDL.
// False when the game read no pad in the last half second.
bool gameRead(uint32_t& buttons, float& lx, float& ly);
void onGameRead(void (*fn)());   // fn runs on the thread that reads the pad, each time the game reads it
void maskMove(bool up, bool down);   // while on, the game sees no "up" and/or no "down" (D-pad, left stick, arrows, W and S)
void press(unsigned buttons);   // adds these pad buttons (the launcher's bits, A is 0x4) to what the game reads, until press(0)
void pressKey(unsigned vk);   // adds this keyboard key (virtual-key code) to what the game reads; 0 lets go
void release();          // ends set(true) at once, so what is held reaches the game as a fresh press
void heartbeat();      // the loop calls this every tick; if it stops for a moment (a stall), the block lifts itself
void hold(bool on);    // a screen or question is up: no input reaches the game until every hold(true) has a hold(false); release() does not end it
void guardWindow(HWND window);   // once the window is known: Escape does not reach the game as a message while a panel of ours has the input
void set(bool on);     // while on, the game sees no pad and no keyboard input
}
