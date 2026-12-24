#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <algorithm>
using std::min;
using std::max;
#include <windows.h>
#include <gdiplus.h>

namespace vp::save_art {
enum class Art { Circle, Autosaving };
// Decode on a worker before the first save. Drawing never performs file I/O.
void init();
bool draw(Gdiplus::Graphics& g, Art art, float x, float y, float w, float h, ULONGLONG now, bool bright = false);
}
