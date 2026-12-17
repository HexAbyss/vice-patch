// Tells Vodka which kind of input was used last, so the game's button prompts follow it (Vodka's LAST_INPUT, see lastinput.cpp).
#pragma once

namespace vp::lastinput {
enum Kind { KeyboardMouse = 1, Pad = 2, PlayStationPad = 3 };
void watch();           // logs each change of the byte (a diagnostic); call every tick
void note(Kind kind);   // does nothing (and logs why, once) if Vodka's byte cannot be found
}
