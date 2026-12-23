#pragma once
#include <cstddef>
namespace vp::save_art {
struct FrameBytes { const unsigned char* data; std::size_t size; };
FrameBytes frameBytes(int id);
}
