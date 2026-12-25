// Tells the launcher which kind of input was used last, so the game's button prompts follow it (see lastinput.cpp).
#pragma once

namespace vp::lastinput {
enum Kind { KeyboardMouse = 1, Pad = 2, PlayStationPad = 3 };
void watch();           // logs each change of the byte (a diagnostic); call every tick
int value();           // the byte now (1 keyboard and mouse, 2 or 3 a pad), 0 before any input, -1 if the launcher's byte cannot be found
void note(Kind kind);   // does nothing (and logs why, once) if the launcher's byte cannot be found
}
