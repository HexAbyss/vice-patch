// The cover over the game while it starts (see README.md in this folder): the title drawn in a layered window, the patch landing on it.
#define NOMINMAX
#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>
using std::max;   // GDI+'s headers want these two names, and NOMINMAX keeps the macros away
using std::min;
#include "cover.h"
#include "intro_video.h"
#include "shared/gamestart.h"
#include "shared/layered.h"
#include "shared/log.h"
#include "shared/settings.h"

using namespace Gdiplus;
using vp::layered::Win;
namespace video = vp::loading_cover::video;

namespace {
constexpr double kPi = 3.14159265358979;
// The timeline, in seconds from the cover's first picture.
constexpr double kFadeIn = 0.9, kLetterAt = 0.9, kLetterStep = 0.11, kLetterLen = 1.4, kPatchAt = 3.2, kPatchLen = 0.85, kZoomLen = 6.8;
constexpr ULONGLONG kAfterTitleMs = 15000;   // longest the cover stays once the game has started (the title screen is up)
constexpr ULONGLONG kMaxMs = 300000;         // longest of all, whatever the game does
constexpr ULONGLONG kFadeOutMs = 1000, kFrameMs = 33;
// The picture is laid out in a 960 x 540 frame and scaled to the window by its height.
constexpr double kFrameW = 960, kFrameH = 540;
constexpr double kPatchW = 340, kPatchH = 110, kChamfer = 26, kPatchScale = 0.75;   // the patch in its own units, and its share of the frame

Win g_win;
ULONG_PTR g_gdip;
bool g_on, g_done, g_dying, g_wasUp;
ULONGLONG g_start, g_dyingAt, g_startedAt, g_lastFrame;
std::unique_ptr<Bitmap> g_bmp, g_bg;
int g_w, g_h;
double g_u, g_ox;   // pixels per frame unit, and the left margin of the frame in a window wider than 16:9
std::vector<std::unique_ptr<GraphicsPath>> g_letters;
double g_clipLen;   // seconds of the looping clip, 0 when it cannot be played (then the title and the patch are shown instead)
ULONGLONG g_passedAt;
double g_cityX, g_titleX0, g_titleX1, g_titleCy;
std::unique_ptr<GraphicsPath> g_tag, g_patchText;

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h, m, w, l);
}

double clamp01(double v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
double easeOut(double t) { t = clamp01(t); return 1 - (1 - t) * (1 - t) * (1 - t); }

// Pink at the title's left to violet at its right, drifting slowly: `q` is the place across 0..1.
Color tone(double q, double t, int alpha, bool tag) {
    double tri = 0.5 - 0.5 * cos(2 * kPi * (q * 0.5 - t * (tag ? 0.03 : 0.035)));
    static const double a[2][3] = {{255, 82, 170}, {232, 84, 222}}, b[2][3] = {{150, 95, 255}, {138, 95, 255}};
    const double* c0 = a[tag]; const double* c1 = b[tag];
    return Color((BYTE)alpha, (BYTE)(c0[0] + (c1[0] - c0[0]) * tri), (BYTE)(c0[1] + (c1[1] - c0[1]) * tri), (BYTE)(c0[2] + (c1[2] - c0[2]) * tri));
}

// A heavy italic title face; the first that is installed.
std::unique_ptr<FontFamily> titleFont() {
    static const wchar_t* names[] = {L"Segoe UI Black", L"Arial Black", L"Segoe UI"};
    for (const wchar_t* n : names) {
        auto f = std::make_unique<FontFamily>(n);
        if (f->IsAvailable()) return f;
    }
    return std::unique_ptr<FontFamily>(FontFamily::GenericSansSerif()->Clone());
}

// Puts `text` in the rectangle (x, y, w, h): bold italic outlines scaled to fill it.
std::unique_ptr<GraphicsPath> fitted(const wchar_t* text, double x, double y, double w, double h) {
    auto fam = titleFont();
    auto p = std::make_unique<GraphicsPath>();
    p->AddString(text, -1, fam.get(), FontStyleItalic | FontStyleBold, 100.0f, PointF(0, 0), StringFormat::GenericTypographic());
    RectF r;
    p->GetBounds(&r);
    if (r.Width < 1 || r.Height < 1) return p;
    Matrix m;
    m.Translate(-r.X, -r.Y);
    m.Scale((REAL)(w / r.Width), (REAL)(h / r.Height), MatrixOrderAppend);
    m.Translate((REAL)x, (REAL)y, MatrixOrderAppend);
    p->Transform(&m);
    return p;
}

// The window's picture: its size, the title cut into letters, and the dark panel behind.
void layout(int w, int h) {
    g_w = w; g_h = h;
    g_u = h / kFrameH;
    g_ox = (w - kFrameW * g_u) / 2;
    g_bmp = std::make_unique<Bitmap>(w, h, PixelFormat32bppPARGB);
    // The panel: a dark violet with a soft vignette.
    g_bg = std::make_unique<Bitmap>(w, h, PixelFormat32bppPARGB);
    {
        Graphics g(g_bg.get());
        SolidBrush edge(Color(255, 35, 32, 49));
        g.FillRectangle(&edge, 0, 0, w, h);
        GraphicsPath ell;
        ell.AddEllipse((REAL)(w * 0.5 - w * 0.62), (REAL)(h * 0.5 - h * 0.7), (REAL)(w * 1.24), (REAL)(h * 1.4));
        PathGradientBrush pg(&ell);
        pg.SetCenterColor(Color(255, 52, 47, 72));
        Color sur(255, 35, 32, 49);
        int n = 1;
        pg.SetSurroundColors(&sur, &n);
        g.FillRectangle(&pg, 0, 0, w, h);
    }
    g_letters.clear();
    double u = g_u, x0 = g_ox + (kFrameW - 775) / 2 * u, y0 = 186 * u;
    auto full = fitted(L"VICE CITY", x0, y0, 775 * u, 114 * u);
    GraphicsPathIterator it(full.get());
    for (;;) {
        auto sub = std::make_unique<GraphicsPath>();
        BOOL closed;
        if (it.NextSubpath(sub.get(), &closed) <= 0) break;
        g_letters.push_back(std::move(sub));
    }
    g_titleX0 = x0; g_titleX1 = x0 + 775 * u; g_titleCy = 243 * u;
    double cx0 = 1e9, cx1 = -1e9;
    for (size_t i = g_letters.size() >= 8 ? g_letters.size() - 4 : g_letters.size() / 2; i < g_letters.size(); i++) {
        RectF r; g_letters[i]->GetBounds(&r);
        cx0 = min<double>(cx0, r.X); cx1 = max<double>(cx1, r.X + r.Width);
    }
    g_cityX = (cx0 + cx1) / 2;
    // The patch in its own units: a tag with two cut corners, and its lettering.
    g_tag = std::make_unique<GraphicsPath>();
    PointF poly[6] = {PointF((REAL)kChamfer, 0), PointF((REAL)kPatchW, 0), PointF((REAL)kPatchW, (REAL)(kPatchH - kChamfer)), PointF((REAL)(kPatchW - kChamfer), (REAL)kPatchH),
                      PointF(0, (REAL)kPatchH), PointF(0, (REAL)kChamfer)};
    g_tag->AddPolygon(poly, 6);
    g_patchText = fitted(L"PATCH", kPatchW * 0.06, kPatchH * 0.5 - kPatchH * 0.275, kPatchW * 0.88, kPatchH * 0.55);
}

// ---- the palms behind the lettering: a tapering trunk, and fronds with leaflets that flutter -------------------------------------------------------
struct Lcg {
    unsigned s;
    explicit Lcg(unsigned seed) : s(seed * 2654435761u + 12345u) {}
    double next() { s = s * 1664525u + 1013904223u; return ((s >> 8) & 0xFFFF) / 65536.0; }
};
struct Spec { double spd, amp, bend, tw, fs; };
struct Palm { double fx, lean, ph, h; Spec sp; };
const Palm kPalms[3] = {{0.0655, 11.3, 0.0, 81, {1.2, 7, -1.0, 9, 6}}, {0.538, -3.6, 1.7, 87, {1.7, 4, 1.4, 11, 9}}, {0.96, -5.7, 3.1, 83, {1.0, 9, 0.4, 8, 5}}};
const double kFronds[9][2] = {{-174, .95}, {-152, 1.0}, {-130, .98}, {-110, .8}, {-90, .62}, {-70, .8}, {-50, .98}, {-28, 1.0}, {-6, .95}};

void drawPalm(Graphics& g, const Palm& p, double t, double grow) {
    double h = p.h * grow, zs = 0.315, ph = p.ph, lean = p.lean * grow;
    if (h < 2) return;
    double bx = p.fx * kPatchW, by = kPatchH + 2;
    double sw = sin(t * p.sp.spd + ph), amp = p.sp.amp * zs * 0.5, bend = p.sp.bend * 0.2;
    PointF pts[17];
    for (int i = 0; i < 17; i++) {
        double u = i / 16.0;
        pts[i] = PointF((REAL)(bx + lean * u * u + bend * sin(u * kPi) * h * .06 + sw * amp * u * u * u), (REAL)(by - h * u));
    }
    SolidBrush ink(Color(255, 84, 36, 150));
    double tw = max(1.6, p.sp.tw * zs * 1.15);
    PointF poly[34];
    for (int i = 0; i < 17; i++) {
        int j = min(i + 1, 16), i0 = max(i - 1, 0);
        double dx = pts[j].X - pts[i0].X, dy = pts[j].Y - pts[i0].Y, n = hypot(dx, dy);
        if (n == 0) n = 1;
        double w = tw * (1 - .42 * i / 16) * .5 + (i == 0 ? tw * .22 : 0), nx = -dy / n, ny = dx / n;
        poly[i] = PointF((REAL)(pts[i].X + nx * w), (REAL)(pts[i].Y + ny * w));
        poly[33 - i] = PointF((REAL)(pts[i].X - nx * w), (REAL)(pts[i].Y - ny * w));
    }
    g.FillPolygon(&ink, poly, 34);
    double cx = pts[16].X, cy = pts[16].Y, FL = 36 * zs / .4;
    Pen pen(Color(255, 84, 36, 150), 1.0f);
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    for (int j = 0; j < 9; j++) {
        double a = kFronds[j][0] + 7 * sin(ph * 3 + j) + p.sp.fs * .4 * sin(t * (p.sp.spd + .5) + ph + j * .7) * 3;
        double L = FL * kFronds[j][1] * (.94 + .1 * sin(ph * 5 + j * 2)), ca = cos(a * kPi / 180), sa = sin(a * kPi / 180), gr = .85 * fabs(ca) + .12;
        Lcg rg((unsigned)((int)(ph * 100) * 31 + j * 7 + 1));
        double gust = sin(t * .9 + ph + j * .5) * .6 + sin(t * 1.7 + j * 1.3) * .4;
        PointF prev((REAL)cx, (REAL)cy);
        const int N = 26;
        for (int i = 1; i <= N; i++) {
            double s = i / (double)N;
            double px = cx + L * s * ca + sin(t * 1.3 + ph + j + s * 4) * .5 * s, py = cy + L * (s * sa + gr * s * s) + sin(t * 1.1 + j * 2 + s * 3) * .6 * s;
            pen.SetWidth((REAL)(1.5 * (1 - .55 * s)));
            g.DrawLine(&pen, prev, PointF((REAL)px, (REAL)py));
            double tx = px - prev.X, ty = py - prev.Y, n = hypot(tx, ty);
            if (n == 0) n = 1;
            tx /= n; ty /= n;
            if (s > .08) {
                for (int sg = 1; sg >= -1; sg -= 2) {
                    if (rg.next() < .2) continue;
                    double ll = (L * .30 * pow(sin(kPi * min(1.0, s * .92 + .06)), .7) + 1.0) * (.55 + .75 * rg.next());
                    double fl = gust * .10 * s + sin(t * 1.8 + ph + j + i * .7 * sg) * .09 * s;
                    double ang = .78 + (rg.next() - .5) * .55 + fl, c2 = cos(ang), s2 = sin(ang);
                    double vx = tx * c2 + (-ty * sg) * s2, vy = ty * c2 + (tx * sg) * s2 + .35 + .5 * rg.next(), vn = hypot(vx, vy);
                    vx /= vn; vy /= vn;
                    double ox = (rg.next() - .5) * .9, lw = .7 + .7 * rg.next();
                    pen.SetWidth((REAL)lw);
                    g.DrawLine(&pen, PointF((REAL)(px + tx * ox), (REAL)(py + ty * ox)), PointF((REAL)(px + tx * ox + vx * ll), (REAL)(py + ty * ox + vy * ll)));
                }
            }
            prev = PointF((REAL)px, (REAL)py);
        }
    }
}

// ---- one picture ---------------------------------------------------------------------------------------------------------------------------------
void render(double clock, double fadeOut) {
    Graphics g(g_bmp.get());
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetCompositingMode(CompositingModeSourceCopy);
    g.DrawImage(g_bg.get(), 0, 0, g_w, g_h);
    g.SetCompositingMode(CompositingModeSourceOver);
    if (g_clipLen > 0) {   // the clip, as large as fits, in the middle, going round until the cover goes; a short fade up from black at the start
        const uint32_t* px; int vw, vh;
        if (video::frame(fmod(clock, g_clipLen), px, vw, vh)) {
            Bitmap f(vw, vh, vw * 4, PixelFormat32bppRGB, (BYTE*)px);
            double sc = min((double)g_w / vw, (double)g_h / vh), dw = vw * sc, dh = vh * sc;
            g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
            g.DrawImage(&f, (REAL)((g_w - dw) / 2), (REAL)((g_h - dh) / 2), (REAL)dw, (REAL)dh);
        }
        if (clock < 0.3) { SolidBrush black(Color((BYTE)(255 * (1 - clock / 0.3)), 0, 0, 0)); g.FillRectangle(&black, 0, 0, g_w, g_h); }
        vp::layered::blit(g_win, *g_bmp, (BYTE)(255 * (1 - fadeOut)));
        return;
    }
    double t = clock;
    double u = g_u, cxm = g_w / 2.0, cym = g_h / 2.0;
    double zoom = 1 + 0.06 * (1 - easeOut(t / kZoomLen));
    Matrix zm;   // the slow push-in, about the middle of the window
    zm.Translate((REAL)-cxm, (REAL)-cym);
    zm.Scale((REAL)zoom, (REAL)zoom, MatrixOrderAppend);
    zm.Translate((REAL)cxm, (REAL)cym, MatrixOrderAppend);

    // The letters fade up one after another, rising a little.
    int n = (int)g_letters.size();
    for (int i = 0; i < n; i++) {
        double k = easeOut((t - (kLetterAt + i * kLetterStep)) / kLetterLen);
        if (k <= 0) continue;
        RectF r;
        g_letters[i]->GetBounds(&r);
        double cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2, sc = 1.07 - 0.07 * k;
        Matrix m;
        m.Translate((REAL)-cx, (REAL)-cy);
        m.Scale((REAL)sc, (REAL)sc, MatrixOrderAppend);
        m.Translate((REAL)cx, (REAL)(cy + 16 * u * (1 - k)), MatrixOrderAppend);
        m.Multiply(&zm, MatrixOrderAppend);
        std::unique_ptr<GraphicsPath> p(g_letters[i]->Clone());
        p->Transform(&m);
        LinearGradientBrush br(PointF((REAL)g_titleX0, 0), PointF((REAL)g_titleX1, 0), Color(0, 0, 0), Color(0, 0, 0));
        Color col[17]; REAL pos[17];
        for (int s = 0; s < 17; s++) { pos[s] = s / 16.0f; col[s] = tone(s / 16.0, t, (int)(255 * k), false); }
        br.SetInterpolationColors(col, pos, 17);
        g.FillPath(&br, p.get());
    }

    // The patch flies in from the top right, turns to 40 degrees and presses onto the last four letters.
    double pu = (t - kPatchAt) / kPatchLen;
    if (pu > 0) {
        double eo = pu < 1 ? 0.5 - 0.5 * cos(kPi * pu) : 1;
        eo = pow(eo, 1.15);
        double fx1 = g_cityX, fy1 = g_titleCy + 8 * u, fx0 = g_ox + (kFrameW + 260) * u, fy0 = -220 * u;
        double px = fx0 + (fx1 - fx0) * eo, py = fy0 + (fy1 - fy0) * eo, ang = 40 + 95 * (1 - eo), sz = 1.14 + 0.35 * (1 - eo);
        if (pu > 1) {
            double v = (pu - 1) * kPatchLen / .22;
            if (v < 1) sz = 1.14 - 0.07 * sin(v * kPi);
        }
        double f = kPatchScale * sz * u, dist = ((1 - eo) * 34 + 7) * u;
        Matrix m;   // tag units to the window, with the push-in
        m.Translate((REAL)(-kPatchW / 2), (REAL)(-kPatchH / 2));
        m.Scale((REAL)f, (REAL)f, MatrixOrderAppend);
        m.Rotate((REAL)-ang, MatrixOrderAppend);
        m.Translate((REAL)px, (REAL)py, MatrixOrderAppend);
        m.Multiply(&zm, MatrixOrderAppend);
        // The shadow: the tag's outline, offset and soft by drawing it wider a few times.
        {
            std::unique_ptr<Matrix> c(m.Clone());
            c->Translate((REAL)(dist * .55), (REAL)dist, MatrixOrderAppend);
            std::unique_ptr<GraphicsPath> sp(g_tag->Clone());
            sp->Transform(c.get());
            int base = (int)(255 * (0.45 - 0.18 * (1 - eo)));
            for (int s = 3; s >= 0; s--) {
                Pen pen(Color(max(1, base / 8), 0, 0, 0), (REAL)(s * 3.5 * u + 1));
                pen.SetLineJoin(LineJoinRound);
                g.DrawPath(&pen, sp.get());
            }
            SolidBrush fill(Color(base / 2, 0, 0, 0));
            g.FillPath(&fill, sp.get());
        }
        std::unique_ptr<GraphicsPath> tp(g_tag->Clone());
        tp->Transform(&m);
        RectF tb;
        tp->GetBounds(&tb);
        LinearGradientBrush br(PointF(tb.X, 0), PointF(tb.X + tb.Width, 0), Color(0, 0, 0), Color(0, 0, 0));
        Color col[17]; REAL pos[17];
        for (int s = 0; s < 17; s++) { pos[s] = s / 16.0f; col[s] = tone(s / 16.0, t, 255, true); }
        br.SetInterpolationColors(col, pos, 17);
        g.FillPath(&br, tp.get());
        // Inside the tag, in its own units: the palms, the dashed stitching and the lettering.
        GraphicsState st = g.Save();
        g.MultiplyTransform(&m);
        g.SetClip(g_tag.get());
        double grow = clamp01((t - (kPatchAt + kPatchLen)) / .6);
        grow = 1 - (1 - grow) * (1 - grow) * (1 - grow);
        for (const Palm& p : kPalms) drawPalm(g, p, t, grow);
        {
            const double ins = 6, c = 24;
            PointF poly[7] = {PointF((REAL)(ins + c), (REAL)ins), PointF((REAL)(kPatchW - ins), (REAL)ins), PointF((REAL)(kPatchW - ins), (REAL)(kPatchH - ins - c)),
                              PointF((REAL)(kPatchW - ins - c), (REAL)(kPatchH - ins)), PointF((REAL)ins, (REAL)(kPatchH - ins)), PointF((REAL)ins, (REAL)(ins + c)), PointF((REAL)(ins + c), (REAL)ins)};
            Pen dash(Color(210, 22, 18, 48), 0.9f);
            for (int s = 0; s < 6; s++) {
                double dx = poly[s + 1].X - poly[s].X, dy = poly[s + 1].Y - poly[s].Y, len = hypot(dx, dy);
                int cnt = max(1, (int)(len / 8));
                for (int i = 0; i < cnt; i++) {
                    double a0 = i / (double)cnt, a1 = (i + .62) / cnt;
                    g.DrawLine(&dash, PointF((REAL)(poly[s].X + dx * a0), (REAL)(poly[s].Y + dy * a0)), PointF((REAL)(poly[s].X + dx * a1), (REAL)(poly[s].Y + dy * a1)));
                }
            }
        }
        SolidBrush ink(Color(255, 20, 16, 40));
        g.FillPath(&ink, g_patchText.get());
        g.ResetClip();
        g.Restore(st);
    }

    // From black at the start.
    if (t < kFadeIn) {
        SolidBrush black(Color((BYTE)(255 * (1 - t / kFadeIn)), 0, 0, 0));
        g.FillRectangle(&black, 0, 0, g_w, g_h);
    }
    vp::layered::blit(g_win, *g_bmp, (BYTE)(255 * (1 - fadeOut)));
}

void finish() {
    if (g_win.hwnd) {
        KillTimer(g_win.hwnd, vp::layered::kFocusTimer);
        RemovePropW(g_win.hwnd, L"VicePatchFocusWindow");
        DestroyWindow(g_win.hwnd);
        g_win.hwnd = nullptr;
    }
    video::close();
    g_letters.clear(); g_tag.reset(); g_patchText.reset(); g_bmp.reset(); g_bg.reset();
    if (g_gdip) { GdiplusShutdown(g_gdip); g_gdip = 0; }
    g_done = true;
    vp::log("cover: gone");
}

bool create() {
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdip, &in, nullptr) != Ok) return false;
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"VicePatchCover";
    RegisterClassW(&wc);
    // Click-through: what the player does goes on to the game.
    g_win.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"VicePatchCover", L"Vice Patch", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                 GetModuleHandleW(nullptr), nullptr);
    if (!g_win.hwnd) { GdiplusShutdown(g_gdip); g_gdip = 0; return false; }
    return true;
}
}  // namespace

namespace vp::loading_cover {
bool done() { return g_done; }

void tick(HWND game, ULONGLONG now) {
    if (g_done) return;
    if (!g_on) {
        if (!game) return;
        if (!settings::getInt(L"LoadingCover", L"enabled", 1, 0, 1)) { g_done = true; return; }
        int x, y, w, h;
        double s;
        if (!layered::place(game, 0, 0, 0, 0, true, x, y, w, h, s) || w < 200 || h < 200) return;
        if (!create()) { g_done = true; return; }
        g_on = true; g_start = now;
        g_clipLen = video::open() ? video::length() : 0;
        vp::log("cover: on");
    }
    if (gamestart::started() && !g_startedAt) g_startedAt = now;
    if (gamestart::titleUp()) g_wasUp = true;
    if (!g_dying) {
        bool passed = g_wasUp && !gamestart::titleUp() && gamestart::started();
        if (passed && !g_passedAt) g_passedAt = now;
        bool gone = false;
        const char* why = "";
        // The cover fades the moment the title screen is passed, so the game's own loading screen is in view before its sound returns.
        if (passed) { gone = true; why = "the title screen is passed"; }
        bool late = g_startedAt && now - g_startedAt > kAfterTitleMs && g_clipLen <= 0;
        if (gone || late || now - g_start > kMaxMs || !game) {
            g_dying = true; g_dyingAt = now;
            vp::log("cover: going (%s)", gone ? why : late ? "time" : "gave up");
        }
    }
    if (g_dying && now - g_dyingAt >= kFadeOutMs) { finish(); return; }
    if (!game || !layered::watchFocus(g_win, game)) return;
    if (now - g_lastFrame < kFrameMs) return;
    g_lastFrame = now;
    int x, y, w, h;
    double s;
    if (!layered::place(game, 0, 0, 0, 0, true, x, y, w, h, s) || w < 200 || h < 200) return;
    if (w != g_w || h != g_h) layout(w, h);
    if (!g_win.shown || g_win.x != x || g_win.y != y || g_win.w != w || g_win.h != h) {
        layered::own(g_win.hwnd, game);
        SetWindowPos(g_win.hwnd, nullptr, x, y, w, h, SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW);
        g_win.shown = true;
    }
    g_win.x = x; g_win.y = y; g_win.w = w; g_win.h = h;
    render((now - g_start) / 1000.0, g_dying ? clamp01((double)(now - g_dyingAt) / kFadeOutMs) : 0.0);
}
}  // namespace vp::loading_cover
