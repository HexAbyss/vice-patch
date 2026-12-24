// Plays the embedded intro clip through Windows' own decoder (Media Foundation), one frame at a time.
#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>

namespace vp::loading_cover::video {
extern const unsigned char kData[];
extern const unsigned kSize;

bool open();                    // false when the clip cannot be played here: the cover then goes straight to the title
double length();                // seconds
// The picture at `t` seconds, `t` going from 0 to length() and round again (the clip is wound back when it does). `w` x `h` pixels, 4 bytes each, rows top to bottom, alpha filled in.
void rewind();
bool frame(double t, const uint32_t*& pixels, int& w, int& h);
void close();
}
