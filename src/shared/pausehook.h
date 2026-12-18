// Tells where the game's pause list is the moment the game builds it, so it never has to be searched for (see pausehook.cpp).
#pragma once
#include <cstdint>

namespace vp::pausehook {
bool install();       // hooks the two game functions; false when the game build differs or a hook fails (nothing is changed then)
uintptr_t list();     // the pause list built last, 0 before the first one; it may be gone by now, the caller checks it still stands
}
