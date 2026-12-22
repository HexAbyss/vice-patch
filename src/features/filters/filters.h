// Takes the game's screen filters off (see README.md in this folder).
#pragma once
#include "shared/feature.h"

namespace vp::filters {
enum Id { Vignette, ColourFilter, FilmGrain, LensEffects, HeatHaze, Count };

// How much of the game's filter is kept: 0 = off, 100 = the game's own (the default). Saved in the INI as soon as it is set.
int kept(Id id);
void setKept(Id id, int percent);
const wchar_t* key(Id id);   // the key the choice has in the INI
bool available();   // the hook is in place (the game build is the supported one)

extern const Feature feature;
}
