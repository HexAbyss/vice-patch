// Which device the player used last, found by this mod alone: the keyboard and mouse through low-level hooks (injected input,
// such as Vodka's mouse made from the stick, is left out), and the pads by reading them (XInput, and Windows.Gaming.Input for the
// pads XInput does not show, such as a PlayStation one). Nothing here asks the game, Vodka or the launcher.
#pragma once

namespace vp::devices {
enum class Kind { None, KeyboardMouse, Xbox, PlayStation };
void start();       // sets the keyboard and mouse hooks (once)
void poll();        // once per tick: reads the pads
Kind last();        // the device of the latest real input, None before any
Kind plugged();     // a pad that is plugged in (PlayStation first), None if there is none
}
