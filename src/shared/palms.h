// The palm silhouettes of the mod's full-screen pages, drawn from two masks (see palms_data.h). Include after <algorithm> with
// `using std::max; using std::min;`, which GDI+'s headers need.
#pragma once
#include <windows.h>
#include <gdiplus.h>

namespace vp::palms {
// One palm, `height` tall in the 1080p units with its trunk's foot on the bottom edge, in one flat colour. `x` is the left edge.
void draw(Gdiplus::Graphics& g, double s, int which, double x, double height, bool flip, Gdiplus::Color tone);
}
