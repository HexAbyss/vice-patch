// The Mods page, opened from the pause menu's Mods row (see README.md in this folder).
#pragma once
#include "shared/feature.h"

namespace vp::mods_menu {
void open();       // the page comes up; the game's input is hidden until it is closed
bool isOpen();
extern const Feature feature;
}
