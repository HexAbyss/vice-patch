#include "shared/save_art.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
using namespace Gdiplus;
namespace vp::save_art {
namespace {
Bitmap* frames[2][48]{};
std::atomic<bool> started{false}, ready{false};
Bitmap* decode(int id) {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&decode), &module)) return nullptr;
    HRSRC resource = FindResourceW(module, MAKEINTRESOURCEW(id), RT_RCDATA);
    if (!resource) return nullptr;
    DWORD size = SizeofResource(module, resource);
    const void* bytes = LockResource(LoadResource(module, resource));
    if (!bytes || !size) return nullptr;
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!mem) return nullptr;
    void* dst = GlobalLock(mem);
    if (!dst) { GlobalFree(mem); return nullptr; }
    memcpy(dst, bytes, size);
    GlobalUnlock(mem);
    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &stream))) { GlobalFree(mem); return nullptr; }
    Bitmap* source = Bitmap::FromStream(stream);
    Bitmap* copy = nullptr;
    if (source && source->GetLastStatus() == Ok) {
        copy = new Bitmap(source->GetWidth(), source->GetHeight(), PixelFormat32bppPARGB);
        if (copy && copy->GetLastStatus() == Ok) {
            bool ok;
            {
                Graphics g(copy);
                g.Clear(Color(0, 0, 0, 0));
                ok = g.DrawImage(source, 0, 0, source->GetWidth(), source->GetHeight()) == Ok;
            }
            if (!ok) { delete copy; copy = nullptr; }
        } else { delete copy; copy = nullptr; }
    }
    delete source;
    stream->Release();
    return copy;
}
DWORD WINAPI load(LPVOID) {
    for (int i = 0; i < 48; ++i) {
        frames[0][i] = decode(1000 + i);
        frames[1][i] = decode(1100 + i);
    }
    ready.store(true, std::memory_order_release);
    return 0;
}

// The corner circle, drawn as a shape at the size it is shown (not the picture scaled down): a turning arc whose tail melts away
// into a faint ring, light pink at its head, round at the head. Every pixel is computed (no lines laid side by side, so there are no
// seams and no solid edge), at four times the size, then scaled down with the best filter so its edges are as smooth as the game's.
bool drawRing(Graphics& g, float x, float y, float w, float h, ULONGLONG now) {
    constexpr int kS = 4;
    const int bw = std::max(8, (int)std::lround(w * kS)), bh = std::max(8, (int)std::lround(h * kS));
    Bitmap big(bw, bh, PixelFormat32bppPARGB);
    if (big.GetLastStatus() != Ok) return false;
    BitmapData data;
    const Rect whole(0, 0, bw, bh);
    if (big.LockBits(&whole, ImageLockModeWrite, PixelFormat32bppPARGB, &data) != Ok) return false;
    const float size = (float)std::min(bw, bh), stroke = size * 0.14f, cx = bw * 0.5f, cy = bh * 0.5f;
    const float radius = size * 0.5f - stroke * 0.5f - size * 0.04f;   // the middle of the band
    const float turn = float(now % 1200) / 1200.f * 360.f, head = turn - 90.f, sweep = 290.f;   // one turn in 1.2 s, clockwise
    const float headX = cx + radius * std::cos(head * 0.017453293f), headY = cy + radius * std::sin(head * 0.017453293f);
    constexpr float kTrack = 0.16f;   // how much of the pink the faint ring shows where the arc is gone
    const float kHalo = size * 0.029f;   // the edge width beyond the pink: a share of the circle, so it scales like everything else
    const float R = 248.f, G = 134.f, B = 178.f, kEdgeR = 104.f, kEdgeG = 26.f, kEdgeB = 66.f;   // the pink, and its deep shade for the edge
    for (int py = 0; py < bh; ++py) {
        auto* row = reinterpret_cast<uint32_t*>(static_cast<BYTE*>(data.Scan0) + (size_t)py * data.Stride);
        for (int px = 0; px < bw; ++px) {
            const float dx = px + 0.5f - cx, dy = py + 0.5f - cy;
            const float r = std::sqrt(dx * dx + dy * dy);
            const float band = std::clamp(stroke * 0.5f - std::fabs(r - radius) + 0.5f, 0.f, 1.f);
            float arc = 0.f;
            if (band > 0.f) {
                float behind = head - std::atan2(dy, dx) * 57.29578f;   // degrees behind the head
                behind -= 360.f * std::floor(behind / 360.f);
                if (behind <= sweep) {
                    const float u = std::min(1.f, (1.f - behind / sweep) / 0.75f);
                    arc = u * u * (3.f - 2.f * u);
                }
            }
            const float hx = px + 0.5f - headX, hy = py + 0.5f - headY;
            const float cap = std::clamp(stroke * 0.5f - std::sqrt(hx * hx + hy * hy) + 0.5f, 0.f, 1.f);   // the round head
            const float a = std::max(band * (kTrack + (1.f - kTrack) * arc), cap);
            // A soft edge of a deep pink round the arc, as strong as the arc is (none where the tail has melted away), and round the
            // head too, so it follows the whole shape. It keeps the ring readable over a light scene and sits quietly over a dark one.
            const float strength = kTrack + (1.f - kTrack) * arc;
            const float ringEdge = std::clamp(stroke * 0.5f + kHalo - std::fabs(r - radius) + 0.5f, 0.f, 1.f) * strength;
            const float capEdge = std::clamp(stroke * 0.5f + kHalo - std::sqrt(hx * hx + hy * hy) + 0.5f, 0.f, 1.f);
            const float edge = std::max(ringEdge, capEdge) * 0.6f;
            const float outA = a + edge * (1.f - a), under = edge * (1.f - a);
            row[px] = ((uint32_t)std::lround(outA * 255) << 24) | ((uint32_t)std::lround(R * a + kEdgeR * under) << 16) |
                      ((uint32_t)std::lround(G * a + kEdgeG * under) << 8) | (uint32_t)std::lround(B * a + kEdgeB * under);
        }
    }
    big.UnlockBits(&data);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    g.SetCompositingQuality(CompositingQualityHighQuality);
    return g.DrawImage(&big, RectF(x, y, w, h), 0, 0, (REAL)bw, (REAL)bh, UnitPixel) == Ok;
}
}
void init() {
    if (started.exchange(true)) return;
    HANDLE thread = CreateThread(nullptr, 0, load, nullptr, 0, nullptr);
    if (thread) { SetThreadPriority(thread, THREAD_PRIORITY_BELOW_NORMAL); CloseHandle(thread); }
    else started.store(false);
}
bool draw(Graphics& g, Art art, float x, float y, float w, float h, ULONGLONG now, bool bright) {
    if (!ready.load(std::memory_order_acquire)) return false;
    Bitmap* b = frames[art == Art::Circle ? 0 : 1][(now / 25) % 48];
    if (!b) return false;
    g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
    if (!bright) return g.DrawImage(b, RectF(x, y, w, h)) == Ok;
    return drawRing(g, x, y, w, h, now);
}
}
