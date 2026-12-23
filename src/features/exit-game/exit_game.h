#pragma once
#include "shared/feature.h"

namespace vp::exit_game {
// Install the native pause hooks as soon as the game image is available.
void prepare();
extern const Feature feature;
}
