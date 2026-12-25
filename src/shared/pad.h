// Game pad input. The launcher reads pads through its own SDL3 (so PlayStation pads work), so this asks that same SDL for
// the pads it already opened, and XInput as well.
#pragma once
#include <cstdint>
#include <string>

namespace vp::pad {
enum class Button { South = 0, East = 1, West = 2, RightStick = 8, LeftShoulder = 9, RightShoulder = 10 };   // SDL's numbers; South is Xbox A / PlayStation cross, the shoulders are LB/RB and L1/R1
bool playStation();   // the pad the launcher opened is a PlayStation one (its buttons are marked with shapes, not letters)
std::string describe();   // the devices the checks see, for the log
bool connected();   // a pad is plugged in (XInput, or one the launcher opened through SDL)
bool down(Button b);
int sideways();    // -1 left, +1 right, 0 neither: the D-pad or the left stick
int direction();   // -1 up, +1 down, 0 neither: the D-pad or the left stick
uint64_t signature();   // changes when any button or stick moves (a stick's drift is ignored)
}
