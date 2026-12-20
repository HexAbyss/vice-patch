#define NOMINMAX
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
using std::max;   // GDI+'s headers want these two names, and NOMINMAX keeps the macros away
using std::min;
#include "screen.h"
#include "shared/palms.h"
#include "shared/layered.h"
#include "shared/log.h"
#include "shared/pad.h"
#include "shared/ui.h"

using namespace Gdiplus;
using vp::layered::Win;

namespace {
// The save screen's layout at 1080p.
// The columns across, in the 1920-unit layout; `g_c` holds them in units of the scale for the window being drawn (see layered::Frame), as
// shares of the content's width.
struct Cols { double listX, listW, panelX, panelW, footerRight; };
constexpr Cols kRef = {70, 944, 1142, 708, 1842};
constexpr double kListY = 190, kRowH = 64, kFooterY = 1021;
Cols g_c = kRef;
void fit(const vp::layered::Frame& f) {
    g_c = {f.u(kRef.listX), f.uw(kRef.listW), f.u(kRef.panelX), f.uw(kRef.panelW), f.u(kRef.footerRight)};
}
constexpr size_t kMaxRows = 11;

Win g_win;
ULONG_PTR g_gdip;
int g_click, g_wheel;
double g_notesMax;
bool g_padInUse, g_ps;
RECT g_yes, g_no, g_extra, g_langPrev, g_langNext;
std::vector<RECT> g_tabs;   // the language tabs on show, in the window's own coordinates
std::vector<RECT> g_rows;   // the rows, in the window's own coordinates

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_LBUTTONDOWN: {
        POINT p{(short)LOWORD(l), (short)HIWORD(l)};
        if (PtInRect(&g_yes, p)) g_click = 1;
        else if (PtInRect(&g_no, p)) g_click = 2;
        else if (PtInRect(&g_extra, p)) g_click = 5;
        else if (PtInRect(&g_langPrev, p)) g_click = 3;
        else if (PtInRect(&g_langNext, p)) g_click = 4;
        else for (size_t i = 0; i < g_tabs.size(); i++) if (!IsRectEmpty(&g_tabs[i]) && PtInRect(&g_tabs[i], p)) g_click = 100 + (int)i;
        else for (size_t i = 0; i < g_rows.size(); i++) if (PtInRect(&g_rows[i], p)) g_click = 10 + (int)i;
        return 0;
    }
    case WM_MOUSEWHEEL: g_wheel += GET_WHEEL_DELTA_WPARAM(w) / WHEEL_DELTA; return 0;
    case WM_SETCURSOR: SetCursor(g_padInUse ? nullptr : LoadCursor(nullptr, IDC_ARROW)); return TRUE;
    }
    return DefWindowProcW(h, m, w, l);
}

void roundRect(GraphicsPath& p, double x, double y, double w, double h, double r) {
    REAL d = (REAL)(r * 2);
    p.AddArc((REAL)x, (REAL)y, d, d, 180, 90);
    p.AddArc((REAL)(x + w - d), (REAL)y, d, d, 270, 90);
    p.AddArc((REAL)(x + w - d), (REAL)(y + h - d), d, d, 0, 90);
    p.AddArc((REAL)x, (REAL)(y + h - d), d, d, 90, 90);
    p.CloseFigure();
}

// The sky of a late afternoon: blue-violet at the top, lilac, then pink and a warm peach at the horizon, with a glow where the sun sets.
void sky(Graphics& g, int w, int h) {
    LinearGradientBrush sky(Point(0, 0), Point(0, h), Color(255, 88, 76, 170), Color(255, 255, 190, 110));
    Color col[5] = {Color(255, 88, 76, 170), Color(255, 150, 98, 188), Color(255, 214, 118, 172), Color(255, 248, 156, 134), Color(255, 255, 190, 110)};
    REAL pos[5] = {0.0f, 0.32f, 0.58f, 0.8f, 1.0f};
    sky.SetInterpolationColors(col, pos, 5);
    g.FillRectangle(&sky, -1, -1, w + 2, h + 2);

    GraphicsPath glow;
    glow.AddEllipse((REAL)(w * 0.2), (REAL)(h * 0.66), (REAL)(w * 0.6), (REAL)(h * 0.7));
    PathGradientBrush sun(&glow);
    sun.SetCenterColor(Color(130, 255, 214, 150));
    Color edge(0, 255, 160, 140);
    int n = 1;
    sun.SetSurroundColors(&edge, &n);
    g.FillPath(&sun, &glow);
}

// The palms come in three depths. Far ones are lighter and fainter, near ones deeper.
void palms(Graphics& g, int w, double s, int depth) {
    double rw = w / s;   // the width in the 1080p units
    Color farTone(120, 150, 80, 160), midTone(185, 112, 52, 128), nearTone(235, 78, 30, 100);
    if (depth == 0) {
        vp::palms::draw(g, s, 0, rw * 0.17, 470, true, farTone);
        vp::palms::draw(g, s, 1, rw - rw * 0.25, 430, false, farTone);
    } else if (depth == 1) {
        vp::palms::draw(g, s, 1, -40, 760, true, midTone);
        vp::palms::draw(g, s, 0, rw - 330, 900, true, midTone);
    } else {
        vp::palms::draw(g, s, 0, -70, 1010, false, nearTone);
        vp::palms::draw(g, s, 1, rw - 250, 1040, false, nearTone);
    }
}

// Mist over what has been drawn so far: a milky lilac haze that thickens toward the bottom. `strength` is its share of the full haze.
void mist(Graphics& g, int w, int h, double strength) {
    LinearGradientBrush m(Point(0, 0), Point(0, h), Color(0, 190, 150, 205), Color(0, 190, 150, 205));
    const double at[4] = {30, 62, 88, 112};
    Color mc[4];
    for (int i = 0; i < 4; i++) mc[i] = Color((BYTE)(at[i] * strength), 190, 150, 205);
    REAL mp[4] = {0.0f, 0.4f, 0.75f, 1.0f};
    m.SetInterpolationColors(mc, mp, 4);
    g.FillRectangle(&m, 0, 0, w, h);
}

// One depth of palms, softened by the air in front of it: drawn on its own, blurred (shrunk by `blur` and stretched back, with `keep` of
// the sharp picture left on top) and laid over what is behind.
void palmLayer(Graphics& g, int w, int h, double s, int depth, int blur, float keep) {
    Bitmap layer(w, h, PixelFormat32bppPARGB);
    {
        Graphics lg(&layer);
        lg.SetSmoothingMode(SmoothingModeAntiAlias);
        palms(lg, w, s, depth);
    }
    if (blur > 1) {
        Bitmap shrunk(max(1, w / blur), max(1, h / blur), PixelFormat32bppPARGB);
        { Graphics gs(&shrunk); gs.SetInterpolationMode(InterpolationModeHighQualityBilinear); gs.DrawImage(&layer, Rect(0, 0, shrunk.GetWidth(), shrunk.GetHeight())); }
        g.DrawImage(&shrunk, Rect(0, 0, w, h));
    }
    ColorMatrix k = {1, 0, 0, 0, 0,  0, 1, 0, 0, 0,  0, 0, 1, 0, 0,  0, 0, 0, blur > 1 ? keep : 1.0f, 0,  0, 0, 0, 0, 1};
    ImageAttributes attr;
    attr.SetColorMatrix(&k);
    g.DrawImage(&layer, Rect(0, 0, w, h), 0, 0, w, h, UnitPixel, &attr);
}

// The sky is the same every time, so it is drawn once per window size and only copied afterwards: drawing it takes a few hundred
// milliseconds, far too long to repeat on every change of the page. The landscape is in layers and the mist falls between them, so the
// farther a palm is the more of the mist lies over it and the softer it is: the far ones dissolve, the near ones stay almost sharp.
Bitmap* skyFor(int w, int h, double s) {
    static Bitmap* cached;
    if (cached && (int)cached->GetWidth() == w && (int)cached->GetHeight() == h) return cached;
    delete cached;
    cached = new Bitmap(w, h, PixelFormat32bppPARGB);
    Graphics g(cached);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    sky(g, w, h);
    palmLayer(g, w, h, s, 0, 5, 0.3f);
    mist(g, w, h, 1.0);
    palmLayer(g, w, h, s, 1, 3, 0.6f);
    mist(g, w, h, 0.5);
    palmLayer(g, w, h, s, 2, 2, 0.8f);
    mist(g, w, h, 0.2);
    // Soft plum veils keep the white text readable on the bright parts of the sky: darker toward the bottom and over the list.
    LinearGradientBrush bottom(Point(0, 0), Point(0, h), Color(0, 38, 12, 58), Color(95, 38, 12, 58));
    Color vc[3] = {Color(20, 38, 12, 58), Color(45, 38, 12, 58), Color(95, 38, 12, 58)};
    REAL vp[3] = {0.0f, 0.45f, 1.0f};
    bottom.SetInterpolationColors(vc, vp, 3);
    g.FillRectangle(&bottom, 0, 0, w, h);
    LinearGradientBrush side(Point(0, 0), Point((int)(w * 0.62), 0), Color(85, 38, 12, 58), Color(0, 38, 12, 58));
    g.FillRectangle(&side, 0, 0, (int)(w * 0.62), h);
    return cached;
}

// The layout of the game's save screen: the title block at the top left, the list on the left, the details of the selected entry
// on the right and the prompts at the bottom right.
// A round status icon with a white glyph: a check on teal (up to date), a cross on red (failed), an exclamation mark on orange (an update is available).
void statusIcon(Graphics& g, double s, double cx, double cy, vp::update_feature::screen::Tone tone) {
    using vp::update_feature::screen::Tone;
    double r = 15 * s;
    SolidBrush fill(tone == Tone::Done ? Color(255, 22, 170, 148) : tone == Tone::Failed ? Color(255, 226, 72, 88) : Color(255, 240, 140, 40));
    g.FillEllipse(&fill, (REAL)(cx - r), (REAL)(cy - r), (REAL)(2 * r), (REAL)(2 * r));
    Pen pen(Color(255, 255, 255, 255), (REAL)(3 * s));
    pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound); pen.SetLineJoin(LineJoinRound);
    if (tone == Tone::Done) {
        PointF pts[3] = {PointF((REAL)(cx - 6.5 * s), (REAL)(cy + 0.5 * s)), PointF((REAL)(cx - 1.5 * s), (REAL)(cy + 5.5 * s)), PointF((REAL)(cx + 7 * s), (REAL)(cy - 5 * s))};
        g.DrawLines(&pen, pts, 3);
    } else if (tone == Tone::Failed) {
        double d = 6 * s;
        g.DrawLine(&pen, (REAL)(cx - d), (REAL)(cy - d), (REAL)(cx + d), (REAL)(cy + d));
        g.DrawLine(&pen, (REAL)(cx + d), (REAL)(cy - d), (REAL)(cx - d), (REAL)(cy + d));
    } else {
        g.DrawLine(&pen, (REAL)cx, (REAL)(cy - 7 * s), (REAL)cx, (REAL)(cy + 1.5 * s));
        SolidBrush dot(Color(255, 255, 255, 255));
        g.FillEllipse(&dot, (REAL)(cx - 1.8 * s), (REAL)(cy + 5 * s), (REAL)(3.6 * s), (REAL)(3.6 * s));
    }
}

// A cap at an end of the language tabs: a white rounded square with the button's name in dark, as the game's tab bars have.
void cap(Graphics& g, double s, double x, double cy, const std::wstring& text, const FontFamily& fam, RECT& hit) {
    Font font(&fam, (REAL)(21 * s), FontStyleBold, UnitPixel);
    double w = 40 * s, h = 32 * s, y = cy - h / 2;
    GraphicsPath p;
    roundRect(p, x, y, w, h, 8 * s);
    SolidBrush white(Color(255, 255, 255, 255)), ink(Color(255, 24, 20, 36));
    g.FillPath(&white, &p);
    StringFormat mid;
    mid.SetAlignment(StringAlignmentCenter);
    mid.SetLineAlignment(StringAlignmentCenter);
    mid.SetFormatFlags(StringFormatFlagsNoWrap);
    g.DrawString(text.c_str(), -1, &font, RectF((REAL)x, (REAL)y, (REAL)w, (REAL)h), &mid, &ink);
    hit = {(LONG)x, (LONG)y, (LONG)(x + w), (LONG)(y + h)};
}

bool g_animating = false;   // the tab strip is still moving, so the page has to be drawn again at once

// The language tabs, in the style of the game's own tab bars: slanted tabs of one width, the selected one white, the rest faint, a cap
// with the shoulder button (or the arrow key) at each end. Three tabs show whole and a sliver of the next one hints at more. The strip
// has the same size whatever is selected: changing language slides the tabs and fades the white from one tab to the next.
void languageTabs(Graphics& g, double s, double x0, double right, double cy, const vp::update_feature::screen::View& v, vp::Device device) {
    g_langPrev = g_langNext = RECT{};
    g_tabs.assign(v.languages.size(), RECT{});
    g_animating = false;
    if (v.languages.empty() || right - x0 < 300 * s) return;
    bool pad = device == vp::Device::Pad;
    std::wstring prev = pad ? (g_ps ? L"L1" : L"LB") : L"\x2190", next = pad ? (g_ps ? L"R1" : L"RB") : L"\x2192";
    const FontFamily& head = vp::ui::headingFamily();
    cap(g, s, x0, cy, prev, head, g_langPrev);
    double ax = x0 + 40 * s + 12 * s;   // where the tabs start
    Font font(&head, (REAL)(24 * s), FontStyleRegular, UnitPixel);
    double th = 38 * s, slant = 10 * s, gap = 4 * s, pad2 = 22 * s, sliver = 34 * s;
    int n = (int)v.languages.size();
    std::vector<double> textW;
    double w = 0;
    for (const std::wstring& name : v.languages) {
        std::wstring up = name;
        CharUpperBuffW(up.data(), (DWORD)up.size());
        RectF box;
        g.MeasureString(up.c_str(), -1, &font, PointF(0, 0), StringFormat::GenericTypographic(), &box);
        textW.push_back(box.Width);
        w = max(w, box.Width + 2 * pad2);
    }
    double room = right - 40 * s - 12 * s - ax;
    // The tabs keep the width their longest name needs. A narrow window shows fewer of them (three, else the selected one alone with a
    // sliver of its neighbours, else the selected one alone), and clips the one tab only when even that is wider than the room.
    int whole = 3;
    if (2 * sliver + 3 * w + 2 * gap > room) whole = 1;
    if (2 * sliver + w > room) sliver = 0;
    w = min(w, room - 2 * sliver);
    double ar = ax + 2 * sliver + whole * w + (whole - 1) * gap;

    // A carousel: the selected tab is always the middle one, with the one before and the one after whole and a sliver of the next on
    // each side; after the last comes the first again. `pos` is the unwrapped index in the middle, eased towards `target`.
    static int target = 0;
    static double pos = 1e9;
    static ULONGLONG last = 0;
    int sel = v.languageSelected;
    ULONGLONG now = GetTickCount64();
    double dt = (double)min<ULONGLONG>(now - last, 50);
    last = now;
    if (pos > 1e8) pos = target = sel;
    int step = ((sel - target) % n + n) % n;   // the short way round
    if (step > n / 2) step -= n;
    target += step;
    pos += (target - pos) * (1 - exp(-dt / 55));
    if (fabs(target - pos) < 0.01) pos = target;
    g_animating = pos != target;

    g.SetClip(RectF((REAL)ax, (REAL)(cy - th), (REAL)(ar - ax), (REAL)(2 * th)));
    StringFormat label(StringFormat::GenericTypographic());   // the same format the widths were measured with
    label.SetLineAlignment(StringAlignmentCenter);
    label.SetFormatFlags(StringFormatFlagsNoWrap);
    double y = cy - th / 2;
    for (int idx = (int)floor(pos) - 2; idx <= (int)floor(pos) + 3; idx++) {
        double x = ax + sliver + (idx - pos + whole / 2) * (w + gap);   // the selected tab (idx == pos) comes after the left sliver and the whole tabs before it
        if (x + w < ax || x > ar) continue;
        int lang = ((idx % n) + n) % n;
        double on = max(0.0, 1 - fabs(idx - pos));   // 1 on the selected tab, fading out over a tab's distance
        PointF poly[4] = {PointF((REAL)(x + slant), (REAL)y), PointF((REAL)(x + w), (REAL)y), PointF((REAL)(x + w - slant), (REAL)(y + th)), PointF((REAL)x, (REAL)(y + th))};
        SolidBrush fill(Color((BYTE)(46 + 209 * on), 255, 255, 255));
        g.FillPolygon(&fill, poly, 4);
        Pen rim(Color((BYTE)(60 * (1 - on)), 255, 255, 255), (REAL)max(1.0, s));
        g.DrawPolygon(&rim, poly, 4);
        std::wstring up = v.languages[lang];
        CharUpperBuffW(up.data(), (DWORD)up.size());
        SolidBrush brush(Color(255, (BYTE)(255 - 231 * on), (BYTE)(255 - 235 * on), (BYTE)(255 - 219 * on)));
        g.DrawString(up.c_str(), -1, &font, RectF((REAL)(x + (w - textW[lang]) / 2), (REAL)y, (REAL)(textW[lang] + 4 * s), (REAL)th), &label, &brush);
        RECT r = {(LONG)max(x, ax), (LONG)y, (LONG)min(x + w, ar), (LONG)(y + th)};
        if (r.right > r.left) g_tabs[lang] = r;   // what is cut off cannot be clicked
    }
    g.ResetClip();
    cap(g, s, ar + 12 * s, cy, next, head, g_langNext);
}

// The release notes: plain lines first, then a block for each section that has lines (New, Better, Fix, Thanks, in that order). A block
// is a small coloured dot and the section's title in the heading font, then a hyphen and a line for each note, the hyphens under the
// title's first letter and the text wrapped under itself. The block is clipped to top..bottom (1080p units) and scrolls; a thin bar at
// its right, as on the Mods page, shows the share in view. After the last note, with room around it, comes that image, on the
// right.
void notes(Graphics& g, double s, double px, double top, double pw, double bottom, const vp::update_feature::screen::View& v) {
    const FontFamily& head = vp::ui::headingFamily();
    FontFamily seg(L"Segoe UI");
    Font body(&seg, (REAL)(24 * s), FontStyleRegular, UnitPixel), title(&head, (REAL)(26 * s), FontStyleRegular, UnitPixel);
    SolidBrush soft(Color(255, 244, 236, 250)), white(Color(255, 255, 255, 255));
    const Color dots[5] = {Color(255, 255, 255, 255), Color(255, 45, 212, 191), Color(255, 255, 95, 168), Color(255, 196, 170, 255), Color(255, 255, 214, 120)};
    StringFormat mid;
    mid.SetLineAlignment(StringAlignmentCenter);
    mid.SetFormatFlags(StringFormatFlagsNoWrap | StringFormatFlagsNoClip);
    auto height = [&](const std::wstring& t, double w) {
        RectF box;
        g.MeasureString(t.c_str(), -1, &body, RectF(0, 0, (REAL)(w * s), 4000), nullptr, &box);
        return box.Height / s;
    };
    constexpr double kIndent = 22, kTextAt = 44, kBarGap = 14;
    double view = bottom - top, at = 0;   // `at`: how far down the notes' own layout has got
    struct Piece { int kind; double y, h; const std::wstring* text; };
    std::vector<Piece> pieces;
    for (int kind = 0; kind < 5; kind++) {
        bool any = false;
        for (const auto& n : v.notes) any = any || n.kind == kind;
        if (!any) continue;
        if (at > 0) at += 22;
        if (kind) { pieces.push_back({kind, at, 34, nullptr}); at += 40; }
        for (const auto& n : v.notes) {
            if (n.kind != kind) continue;
            double h = height(n.text, pw - (kind ? kTextAt : 0));
            pieces.push_back({kind, at, h, &n.text});
            at += h + 8;
        }
    }
    g_notesMax = max(0.0, at - 8 - view);
    double scroll = max(0.0, min(v.scroll, g_notesMax));
    g.SetClip(RectF((REAL)((px - 8) * s), (REAL)(top * s), (REAL)((pw + 16) * s), (REAL)(view * s)));
    for (const Piece& p : pieces) {
        double y = top + p.y - scroll;
        if (y + p.h < top || y > bottom) continue;
        if (!p.text) {
            SolidBrush dot(dots[p.kind]);
            g.FillEllipse(&dot, (REAL)(px * s), (REAL)((y + 12) * s), (REAL)(10 * s), (REAL)(10 * s));
            std::wstring up = v.sections[p.kind - 1];
            CharUpperBuffW(up.data(), (DWORD)up.size());
            g.DrawString(up.c_str(), -1, &title, RectF((REAL)((px + kIndent) * s), (REAL)(y * s), (REAL)((pw - kIndent) * s), (REAL)(34 * s)), &mid, &white);
            continue;
        }
        if (p.kind) {
            Pen hyphen(Color(230, 255, 255, 255), (REAL)(2 * s));
            g.DrawLine(&hyphen, (REAL)((px + kIndent) * s), (REAL)((y + 16) * s), (REAL)((px + kIndent + 12) * s), (REAL)((y + 16) * s));
        }
        double indent = p.kind ? kTextAt : 0;
        g.DrawString(p.text->c_str(), -1, &body, RectF((REAL)((px + indent) * s), (REAL)(y * s), (REAL)((pw - indent) * s), (REAL)((p.h + 6) * s)), nullptr, &soft);
    }
    g.ResetClip();
    if (g_notesMax > 0) {
        double total = view + g_notesMax;
        SolidBrush track(Color(50, 255, 255, 255)), thumb(Color(200, 255, 255, 255));   // the Mods page's bar is plum on its dark page; this sky is brighter
        double bx = px + pw + kBarGap;
        g.FillRectangle(&track, (REAL)(bx * s), (REAL)(top * s), (REAL)(6 * s), (REAL)(view * s));
        g.FillRectangle(&thumb, (REAL)(bx * s), (REAL)((top + view * scroll / total) * s), (REAL)(6 * s), (REAL)(view * view / total * s));
    }
}

void renderScreen(Bitmap& bmp, int w, int h, double s, const vp::update_feature::screen::View& v, vp::Device device) {
    using vp::update_feature::screen::Tone;
    fit(vp::layered::frameOf(w, h, s));
    Graphics g(&bmp);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);
    if (Bitmap* sky = skyFor(w, h, s)) g.DrawImage(sky, 0, 0, w, h);

    const FontFamily& head = vp::ui::headingFamily();
    FontFamily seg(L"Segoe UI");
    SolidBrush white(Color(255, 255, 255, 255)), soft(Color(255, 244, 236, 250)), grey(Color(255, 214, 190, 226)), dark(Color(255, 28, 24, 40)), teal(Color(255, 45, 212, 191));
    StringFormat left, rightAligned;
    left.SetLineAlignment(StringAlignmentCenter);
    left.SetFormatFlags(StringFormatFlagsNoWrap | StringFormatFlagsNoClip);   // CJK fallback fonts are taller than the box made for the heading font
    rightAligned.SetAlignment(StringAlignmentFar);
    rightAligned.SetLineAlignment(StringAlignmentCenter);
    rightAligned.SetFormatFlags(StringFormatFlagsNoWrap);
    auto upper = [](std::wstring t) { CharUpperBuffW(t.data(), (DWORD)t.size()); return t; };
    auto S = [&](double v) { return (REAL)(v * s); };

    // The title: a grey line, then a large white one.
    Font prefixFont(&head, S(38), FontStyleRegular, UnitPixel), titleFont(&head, S(46), FontStyleRegular, UnitPixel);
    g.DrawString(upper(v.prefix).c_str(), -1, &prefixFont, RectF(S(g_c.listX + 2), S(36), S(900), S(52)), &left, &grey);
    g.DrawString(upper(v.title).c_str(), -1, &titleFont, RectF(S(g_c.listX + 2), S(82), S(1100), S(56)), &left, &white);

    // The list. The selected row is the game's white bar fading to lilac; the others have a thin rule under them.
    Font rowFont(&seg, S(26), FontStyleRegular, UnitPixel);
    g_rows.clear();
    for (size_t i = 0; i < v.rows.size() && i < kMaxRows; i++) {
        double y = kListY + kRowH * i, x = g_c.listX, rw = g_c.listW, rh = kRowH;
        const vp::update_feature::screen::Row& row = v.rows[i];
        bool on = (int)i == v.selected, working = row.tone == Tone::Working;
        double ix = x + rw - 34, iy = y + rh / 2;
        // The bar of the selected row, or the share of it that has loaded while the row is being installed (left to right).
        double barW = working ? rw * max(0.0, min(1.0, row.progress)) : rw;
        if (on || working) {
            LinearGradientBrush bar(PointF(S(x), 0), PointF(S(x + rw), 0), Color(255, 255, 255, 255), Color(255, 190, 150, 196));
            Color mid[3] = {Color(255, 255, 255, 255), Color(255, 244, 236, 248), Color(255, 190, 150, 196)};
            REAL pos[3] = {0.0f, 0.4f, 1.0f};
            bar.SetInterpolationColors(mid, pos, 3);
            g.FillRectangle(&bar, S(x), S(y), S(barW), S(rh));
        }
        if (!on && i + 1 < min(v.rows.size(), kMaxRows)) {   // a rule between rows, none after the last
            Pen rule(Color(95, 255, 255, 255), (REAL)max(1.0, s));
            g.DrawLine(&rule, S(x), S(y + rh), S(x + rw), S(y + rh));
        }
        wchar_t pct[8] = L"";
        if (working) swprintf(pct, 8, L"%d%%", (int)(row.progress * 100 + 0.5));
        // Dark text on the loaded part, light on the rest.
        auto label = [&](const wchar_t* text, const RectF& box, StringFormat* fmt) {
            if (!working) { g.DrawString(text, -1, &rowFont, box, fmt, on ? &dark : &soft); return; }
            g.SetClip(RectF(S(x), S(y), S(barW), S(rh)));
            g.DrawString(text, -1, &rowFont, box, fmt, &dark);
            g.SetClip(RectF(S(x + barW), S(y), S(rw - barW), S(rh)));
            g.DrawString(text, -1, &rowFont, box, fmt, &soft);
            g.ResetClip();
        };
        label(row.name.c_str(), RectF(S(x + 18), S(y), S(rw * 0.5), S(rh)), &left);
        if (working) label(pct, RectF(S(x + rw * 0.6), S(y), S(rw * 0.4 - 24), S(rh)), &rightAligned);
        else statusIcon(g, s, ix * s, iy * s, row.tone);
        g_rows.push_back({(LONG)(x * s), (LONG)(y * s), (LONG)((x + rw) * s), (LONG)((y + rh) * s)});
    }

    // The details of the selected entry: its name with the pink rule under it, then its lines.
    Font detailHead(&head, S(40), FontStyleRegular, UnitPixel), body(&seg, S(25), FontStyleRegular, UnitPixel), bold(&seg, S(25), FontStyleBold, UnitPixel);
    double px = g_c.panelX, pw = g_c.panelW;
    g.DrawString(upper(v.detailTitle).c_str(), -1, &detailHead, RectF(S(px), S(kListY - 2), S(pw), S(56)), &left, &white);
    LinearGradientBrush rule(PointF(S(px), 0), PointF(S(px + pw), 0), Color(255, 255, 95, 168), Color(0, 255, 95, 168));
    g.FillRectangle(&rule, S(px), S(kListY + 54), S(pw), (REAL)max(2.0, 2 * s));
    double ly = kListY + 78;
    for (const auto& f : v.facts) {   // "Label: value", the value in bold
        std::wstring label = f.name + L": ";
        RectF box;
        g.MeasureString(label.c_str(), -1, &body, PointF(0, 0), StringFormat::GenericTypographic(), &box);
        g.DrawString(label.c_str(), -1, &body, RectF(S(px), S(ly), S(pw), S(34)), &left, &grey);
        g.DrawString(f.right.c_str(), -1, &bold, RectF(S(px) + box.Width + S(16), S(ly), S(pw), S(34)), &left, &white);
        ly += 36;
    }
    notes(g, s, px, ly + 24, pw, kFooterY - 80, v);
    double footerRight = g_c.footerRight;
    // The result as a notification at the top right: a dark plate with a round icon (a check, or a cross when nothing was installed).
    if (!v.message.empty()) {
        bool done = false;
        for (const auto& r : v.rows) done = done || r.tone == Tone::Done;
        Font msgFont(&seg, S(23), FontStyleBold, UnitPixel);
        RectF box;
        g.MeasureString(v.message.c_str(), -1, &msgFont, PointF(0, 0), StringFormat::GenericTypographic(), &box);
        double th = 52, tw = 18 + 30 + 14 + box.Width / s + 34, tx = footerRight - tw, ty = 40;
        GraphicsPath plate;
        roundRect(plate, tx * s, ty * s, tw * s, th * s, 10 * s);
        // Frosted glass: what is behind the plate, blurred (shrunk and stretched back), under the plum tint.
        RectF at((REAL)(tx * s), (REAL)(ty * s), (REAL)(tw * s), (REAL)(th * s));
        if (Bitmap* behind = bmp.Clone(Rect((int)at.X, (int)at.Y, (int)ceil(at.Width), (int)ceil(at.Height)), PixelFormat32bppPARGB)) {
            Bitmap shrunk(max(1, (int)behind->GetWidth() / 6), max(1, (int)behind->GetHeight() / 6), PixelFormat32bppPARGB);
            { Graphics gs(&shrunk); gs.SetInterpolationMode(InterpolationModeHighQualityBilinear); gs.DrawImage(behind, Rect(0, 0, shrunk.GetWidth(), shrunk.GetHeight())); }
            g.SetClip(&plate);
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.DrawImage(&shrunk, at);
            g.ResetClip();
            delete behind;
        }
        SolidBrush shade(Color(205, 52, 24, 86));
        g.FillPath(&shade, &plate);
        statusIcon(g, s, (tx + 18 + 15) * s, (ty + th / 2) * s, done ? Tone::Done : Tone::Failed);
        StringFormat mid;
        mid.SetLineAlignment(StringAlignmentCenter);
        mid.SetFormatFlags(StringFormatFlagsNoWrap);
        g.DrawString(v.message.c_str(), -1, &msgFont, RectF(S(tx + 18 + 30 + 14), S(ty), S(tw), S(th)), &mid, &white);
    }

    // The prompts, the back one at the far right as in the game's screens.
    double at = footerRight * s;
    g_yes = g_no = g_extra = RECT{};
    if (v.no) at = vp::ui::prompt(g, at, kFooterY * s, s, v.no, false, device, g_ps, g_no) - 26 * s;
    if (v.yes) at = vp::ui::prompt(g, at, kFooterY * s, s, v.yes, true, device, g_ps, g_yes) - 26 * s;
    if (v.extra) at = vp::ui::prompt(g, at, kFooterY * s, s, v.extra, false, device, g_ps, g_extra, true) - 26 * s;
    languageTabs(g, s, g_c.listX * s, min(at - 20 * s, (g_c.listX + g_c.listW + 56) * s), kFooterY * s, v, device);
}
}  // namespace

namespace vp::update_feature::screen {
bool init() {
    if (g_win.hwnd) return true;
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdip, &in, nullptr) != Ok) return false;
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"VicePatchScreen";
    RegisterClassW(&wc);
    g_win.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"VicePatchScreen", L"Vice Patch", WS_POPUP, 0, 0, 1, 1,
                                 nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    return g_win.hwnd != nullptr;
}

bool visible() { return g_win.shown; }

void show(HWND game, const View& v, Device device) {
    int x, y, w, h;
    double s;
    if (!layered::place(game, 0, 0, 0, 0, true, x, y, w, h, s) || w < 200 || h < 200) return;
    // The pointer stays hidden through the short flips between pad and mouse that a stick can cause, and comes back only after the
    // mouse has been the last input for a moment. It is set here every tick: Windows asks for the cursor only when the mouse moves.
    static ULONGLONG mouseSince;
    if (device == Device::Pad) { g_padInUse = true; mouseSince = 0; }
    else if (!mouseSince) mouseSince = GetTickCount64();
    else if (GetTickCount64() - mouseSince > 400) g_padInUse = false;
    if (g_padInUse && g_win.shown) SetCursor(nullptr);
    bool ps = pad::playStation();
    if (ps != g_ps) { g_ps = ps; g_win.key.clear(); }
    if (!g_win.shown || g_win.x != x || g_win.y != y || g_win.w != w || g_win.h != h) {
        SetWindowPos(g_win.hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_win.key.clear();
    }
    g_win.x = x; g_win.y = y; g_win.w = w; g_win.h = h;
    // The game raises its own window now and then, and would end up over the page: if anything is above it, it goes back on top.
    if (g_win.shown) {
        // A window of the game above the page (the game raises its own window now and then) goes back under it. Windows of other
        // programs are left alone, so the page does not fight an overlay that stays on top by itself.
        DWORD pid = GetCurrentProcessId();
        for (HWND w = GetWindow(g_win.hwnd, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
            DWORD owner = 0;
            GetWindowThreadProcessId(w, &owner);
            if (owner != pid || !IsWindowVisible(w)) continue;
            static ULONGLONG lastLog;
            if (GetTickCount64() - lastLog > 1000) {
                wchar_t cls[64] = L"";
                GetClassNameW(w, cls, 64);
                lastLog = GetTickCount64();
                vp::log("update: a window of the game (%ls) went over the page, putting it back on top", cls);
            }
            SetWindowPos(g_win.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            break;
        }
    }
    std::wstring key = std::to_wstring(h) + L"|" + std::to_wstring((int)device) + std::to_wstring((int)ps) + L"|" + std::to_wstring(v.selected) + L"|" + v.prefix + L"|" +
                       v.title + L"|" + v.detailTitle + L"|" + v.message + L"|" + std::to_wstring(v.languageSelected) + L"|" + (v.yes ? v.yes : L"") + L"|" + (v.no ? v.no : L"") + L"|" + (v.extra ? v.extra : L"");
    for (const Row& r : v.rows) key += L"|" + r.name + L"|" + std::to_wstring((int)r.tone) + L"~" + std::to_wstring((int)(r.progress * 200));
    for (const Row& r : v.facts) key += L"|" + r.name + L"|" + r.right;
    for (const auto& n : v.notes) key += L"|" + std::to_wstring(n.kind) + n.text;
    for (const auto& t : v.sections) key += L"|" + t;
    key += L"|" + std::to_wstring((int)v.scroll);
    if (g_animating) key += L"#" + std::to_wstring(GetTickCount64());   // the tabs are sliding: draw every time
    if (key != g_win.key) {
        Bitmap bmp(w, h, PixelFormat32bppPARGB);
        renderScreen(bmp, w, h, s, v, device);
        layered::blit(g_win, bmp);
        g_win.key = key;
    }
    g_win.shown = true;
}

void hide() {
    if (g_win.shown) ShowWindow(g_win.hwnd, SW_HIDE);
    g_win.shown = false;
    g_click = 0;
}

int click() { int c = g_click; g_click = 0; return c; }
double notesMax() { return g_notesMax; }
int wheel() { int w = g_wheel; g_wheel = 0; return w; }
}  // namespace vp::update_feature::screen
