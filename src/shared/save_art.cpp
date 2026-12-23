#include "shared/save_art.h"
#include "shared/save_art_data.h"
#include <atomic>
#include <cstring>
using namespace Gdiplus;
namespace vp::save_art {
namespace {
Bitmap* frames[2][48]{};
std::atomic<bool> started{false}, ready{false};
Bitmap* decode(int id) {
    const FrameBytes frame = frameBytes(id);
    if (!frame.data || !frame.size) return nullptr;
    const DWORD size = static_cast<DWORD>(frame.size);
    const void* bytes = frame.data;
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
}
void init() {
    if (started.exchange(true)) return;
    HANDLE thread = CreateThread(nullptr, 0, load, nullptr, 0, nullptr);
    if (thread) { SetThreadPriority(thread, THREAD_PRIORITY_BELOW_NORMAL); CloseHandle(thread); }
    else started.store(false);
}
bool draw(Graphics& g, Art art, float x, float y, float w, float h, ULONGLONG now) {
    if (!ready.load(std::memory_order_acquire)) return false;
    Bitmap* b = frames[art == Art::Circle ? 0 : 1][(now / 25) % 48];
    if (!b) return false;
    g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
    return g.DrawImage(b, RectF(x, y, w, h)) == Ok;
}
}
