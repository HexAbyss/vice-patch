// Tells when the game has started, which is what begins the startup blocks (see main.cpp). The game has started when the HUD component
// of its opening shows (it comes with the first picture and stays until the button of the title screen is pressed), or, if that
// never happens, a minute after its window appeared. Nothing is read from the screen.
#pragma once
#include "shared/feature.h"

namespace vp::gamestart {
void tick(const Context& c);   // called by the loop before the features
bool started();
bool titleUp();                // the opening is on: the title screen, or the dark picture before it (whether or not the window is in front)
}
