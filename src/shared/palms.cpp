#define NOMINMAX
#include <algorithm>
using std::max;   // GDI+'s headers want these two names, and NOMINMAX keeps the macros away
using std::min;
#include "shared/palms.h"
#include "shared/palms_data.h"

using namespace Gdiplus;

namespace {
// The palm masks, decoded once from the PNGs in palms_data.cpp.
Bitmap* palmImage(int which) {
    static Bitmap* img[2];
    static IStream* stream[2];
    if (!img[which]) {
        const vp::palms::PalmPng& png = vp::palms::kPalms[which];
        HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, png.size);
        if (!mem) return nullptr;
        memcpy(GlobalLock(mem), png.data, png.size);
        GlobalUnlock(mem);
        if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &stream[which]))) { GlobalFree(mem); return nullptr; }
        img[which] = Bitmap::FromStream(stream[which]);   // the stream has to outlive the bitmap
        if (img[which] && img[which]->GetLastStatus() != Ok) { delete img[which]; img[which] = nullptr; }
    }
    return img[which];
}
}  // namespace

namespace vp::palms {
void draw(Graphics& g, double s, int which, double x, double height, bool flip, Color tone) {
    Bitmap* img = palmImage(which);
    if (!img) return;
    double w = height * img->GetWidth() / img->GetHeight();
    PointF corners[3] = {PointF((REAL)((flip ? x + w : x) * s), (REAL)((1080 + 6 - height) * s)), PointF((REAL)((flip ? x : x + w) * s), (REAL)((1080 + 6 - height) * s)),
                         PointF((REAL)((flip ? x + w : x) * s), (REAL)((1080 + 6) * s))};
    float a = tone.GetA() / 255.0f;   // the mask's grey becomes the alpha, the colour is the tone
    ColorMatrix m = {0, 0, 0, a, 0,
                     0, 0, 0, 0, 0,
                     0, 0, 0, 0, 0,
                     0, 0, 0, 0, 0,
                     tone.GetR() / 255.0f, tone.GetG() / 255.0f, tone.GetB() / 255.0f, 0, 1};
    ImageAttributes attr;
    attr.SetColorMatrix(&m);
    g.DrawImage(img, corners, 3, 0, 0, (REAL)img->GetWidth(), (REAL)img->GetHeight(), UnitPixel, &attr);
}
}  // namespace vp::palms
