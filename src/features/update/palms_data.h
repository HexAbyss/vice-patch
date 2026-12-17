// The palm masks the page's background is drawn from: grey PNGs, white where the palm is (see tools/make_palms_data.py).
#pragma once
#include <cstddef>

namespace vp::update_feature {
struct PalmPng { const unsigned char* data; size_t size; };
extern const PalmPng kPalms[2];
}
