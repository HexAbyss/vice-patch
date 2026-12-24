#define NOMINMAX
#include <algorithm>
#include <cmath>
using std::max;   // GDI+'s headers want these two names, and NOMINMAX keeps the macros away
using std::min;
#include "page.h"
#include "shared/layered.h"
#include "shared/log.h"
#include "shared/palms.h"
#include "shared/pad.h"
#include "shared/ui.h"

using namespace Gdiplus;
using vp::layered::Win;
using vp::mods_menu::page::Click;

namespace {
// The Settings page's layout at 1080p.
// The columns across, in the 1920-unit layout. `g_c` holds them in units of the scale for the window being drawn (see layered::Frame): the
// blocks are shares of the content's width, and what sits inside a row is measured from the row's right edge.
struct Cols { double left, listW, panelX, panelW, footerRight, tabsRight, trackX, valueX, textRight, countX, prevX, nextX, switchX, radioX, barX; };
constexpr Cols kRef = {42, 936, 1170, 700, 1870, 999, 680, 915, 767, 790, 902, 938, 883, 936, 988};
constexpr double kRowH = 68.4, kFooterY = 1031;
constexpr double kTrackW = 182;   // a slider
constexpr double kSwitchW = 62, kSwitchH = 32;   // switches
Cols g_c = kRef;
void fit(const vp::layered::Frame& f) {
    g_c.left = f.u(kRef.left); g_c.listW = f.uw(kRef.listW); g_c.panelX = f.u(kRef.panelX); g_c.panelW = f.uw(kRef.panelW);
    g_c.footerRight = f.u(kRef.footerRight); g_c.tabsRight = f.u(kRef.tabsRight);
    double was = kRef.left + kRef.listW, now = g_c.left + g_c.listW;
    auto r = [&](double x) { return now + (x - was); };
    g_c.trackX = r(kRef.trackX); g_c.valueX = r(kRef.valueX); g_c.textRight = r(kRef.textRight); g_c.countX = r(kRef.countX);
    g_c.prevX = r(kRef.prevX); g_c.nextX = r(kRef.nextX); g_c.switchX = r(kRef.switchX); g_c.radioX = r(kRef.radioX); g_c.barX = r(kRef.barX);
}
constexpr double kHeadingH = 98, kListTop = 147, kListBottom = 840, kClipTop = 170;   // headings take 98 px; the list is clipped to kListTop..kListBottom
constexpr double kHeadingText = 65;   // the heading's text centre, from the top of its block

Win g_win;
ULONG_PTR g_gdip;
Click g_click = Click::None;
int g_index, g_value;
bool g_padInUse, g_ps;
RECT g_restore, g_back, g_cap[2];
std::vector<RECT> g_tabs, g_rows, g_tracks, g_prevs, g_nexts;   // in the window's own coordinates; the rows only for settings, g_rowIndex says which
std::vector<int> g_rowIndex;
std::vector<LONG> g_acts;   // the left edge of the area of a row where a click does the row's own action, 0 for none
double g_scroll;   // how rightAlign the list is scrolled, in 1080p units

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_LBUTTONDOWN: {
        POINT p{(short)LOWORD(l), (short)HIWORD(l)};
        if (PtInRect(&g_back, p)) g_click = Click::Back;
        else if (PtInRect(&g_restore, p)) g_click = Click::Restore;
        else {
            for (size_t i = 0; i < g_tabs.size(); i++) if (PtInRect(&g_tabs[i], p)) { g_click = Click::Tab; g_index = (int)i; }
            for (size_t i = 0; i < g_rows.size(); i++) {
                if (!PtInRect(&g_rows[i], p)) continue;
                g_index = g_rowIndex[i];
                g_click = Click::Row;   // the row is selected by any click on it
                g_value = 0;
                if (PtInRect(&g_tracks[i], p)) {   // a slider: where on the track, in thousandths
                    g_click = Click::Slider;
                    g_value = (int)std::lround(1000.0 * (p.x - g_tracks[i].left) / max<LONG>(1, g_tracks[i].right - g_tracks[i].left));
                } else if (PtInRect(&g_prevs[i], p)) { g_click = Click::Step; g_value = -1; }
                else if (PtInRect(&g_nexts[i], p)) { g_click = Click::Step; g_value = 1; }
                else if (g_acts[i] && p.x >= g_acts[i]) g_click = Click::Step;   // the control's own side of a toggle, choice or radio
            }
        }
        return 0;
    }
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

// The page's own purple: lighter and pinker at the top right, darker towards the bottom, palm silhouettes at the right. Drawn once
// per window size and only copied afterwards.
Bitmap* backdropFor(int w, int h, double s) {
    static Bitmap* cached;
    if (cached && (int)cached->GetWidth() == w && (int)cached->GetHeight() == h) return cached;
    delete cached;
    cached = new Bitmap(w, h, PixelFormat32bppPARGB);
    Graphics g(cached);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    LinearGradientBrush side(Point(0, 0), Point(w, 0), Color(255, 98, 62, 105), Color(255, 145, 81, 135));
    Color sc[3] = {Color(255, 98, 62, 105), Color(255, 106, 64, 110), Color(255, 145, 81, 135)};
    REAL sp[3] = {0.0f, 0.45f, 1.0f};
    side.SetInterpolationColors(sc, sp, 3);
    g.FillRectangle(&side, -1, -1, w + 2, h + 2);
    LinearGradientBrush down(Point(0, 0), Point(0, h), Color(0, 36, 18, 44), Color(120, 36, 18, 44));
    Color dc[3] = {Color(0, 36, 18, 44), Color(10, 36, 18, 44), Color(120, 36, 18, 44)};
    REAL dp[3] = {0.0f, 0.4f, 1.0f};
    down.SetInterpolationColors(dc, dp, 3);
    g.FillRectangle(&down, 0, 0, w, h);
    double rw = w / s;
    Color tone(200, 67, 43, 79);
    vp::palms::draw(g, s, 0, rw - 330, 900, true, Color(150, 84, 52, 92));
    vp::palms::draw(g, s, 1, rw - 250, 1040, false, tone);
    vp::palms::draw(g, s, 0, rw * 0.479, 520, false, Color(110, 76, 48, 86));
    return cached;
}

// A cap at an end of the tab bar: a white rounded square with the shoulder button's name in dark.
void cap(Graphics& g, double s, double x, double cy, const std::wstring& text, const FontFamily& fam, RECT& hit) {
    Font font(&fam, (REAL)(20 * s), FontStyleBold, UnitPixel);
    double w = 34 * s, h = 26 * s, y = cy - h / 2;
    GraphicsPath p;
    roundRect(p, x, y, w, h, 6 * s);
    SolidBrush white(Color(255, 255, 255, 255)), ink(Color(255, 24, 20, 36));
    g.FillPath(&white, &p);
    StringFormat mid;
    mid.SetAlignment(StringAlignmentCenter);
    mid.SetLineAlignment(StringAlignmentCenter);
    mid.SetFormatFlags(StringFormatFlagsNoWrap);
    g.DrawString(text.c_str(), -1, &font, RectF((REAL)x, (REAL)y, (REAL)w, (REAL)h), &mid, &ink);
    hit = {(LONG)x, (LONG)y, (LONG)(x + w), (LONG)(y + h)};
}

// The mods as tabs, like the game's: slanted, the selected one white with dark text, the rest faint. The shoulder buttons always sit at the ends,
// even with a single mod.
void tabBar(Graphics& g, double s, const vp::mods_menu::page::View& v, vp::Device device) {
    const FontFamily& head = vp::ui::headingFamily();
    Font font(&head, (REAL)(24 * s), FontStyleRegular, UnitPixel);
    double cy = 100 * s, th = 32 * s, slant = 8 * s, gap = 4 * s, x = (g_c.left + 49) * s;
    bool pad = device == vp::Device::Pad;
    g_cap[0] = g_cap[1] = RECT{};
    cap(g, s, g_c.left * s, cy, pad ? (g_ps ? L"L1" : L"LB") : L"Q", head, g_cap[0]);
    StringFormat label(StringFormat::GenericTypographic());
    label.SetLineAlignment(StringAlignmentCenter);
    label.SetFormatFlags(StringFormatFlagsNoWrap);
    // The tabs are as wide as their names. The right cap sits the same distance from the last tab as the left cap from the first, unless
    // the tabs fill the bar up to its right limit: then it stays there, the tabs are clipped at it, and the strip slides to keep the selected one in view.
    std::vector<double> width(v.tabs.size());
    std::vector<std::wstring> names(v.tabs.size());
    double total = 0;
    for (size_t i = 0; i < v.tabs.size(); i++) {
        names[i] = v.tabs[i];
        CharUpperBuffW(names[i].data(), (DWORD)names[i].size());
        RectF box;
        g.MeasureString(names[i].c_str(), -1, &font, PointF(0, 0), StringFormat::GenericTypographic(), &box);
        width[i] = box.Width + 32 * s;
        total += width[i] + (i ? gap : 0);
    }
    double room = g_c.tabsRight * s - x;
    bool slides = total > room;
    double shift = 0;
    if (slides && v.tab >= 0 && v.tab < (int)v.tabs.size()) {
        double from = 0;
        for (int i = 0; i < v.tab; i++) from += width[i] + gap;
        shift = max(0.0, min(from + width[v.tab] - room, total - room));   // the selected tab ends inside the strip
    }
    g_tabs.assign(v.tabs.size(), RECT{});
    if (slides) g.SetClip(RectF((REAL)x, (REAL)(cy - th), (REAL)room, (REAL)(2 * th)));
    double at = x - shift;
    for (size_t i = 0; i < v.tabs.size(); i++) {
        double w = width[i], y = cy - th / 2;
        bool on = (int)i == v.tab;
        PointF poly[4] = {PointF((REAL)(at + slant), (REAL)y), PointF((REAL)(at + w), (REAL)y), PointF((REAL)(at + w - slant), (REAL)(y + th)), PointF((REAL)at, (REAL)(y + th))};
        SolidBrush fill(on ? Color(255, 249, 249, 249) : Color(255, 111, 79, 118));
        g.FillPolygon(&fill, poly, 4);
        SolidBrush ink(on ? Color(255, 28, 24, 40) : Color(255, 226, 214, 232));
        g.DrawString(names[i].c_str(), -1, &font, RectF((REAL)(at + 16 * s), (REAL)y, (REAL)(w - 24 * s), (REAL)th), &label, &ink);
        RECT r = {(LONG)max(at, x), (LONG)y, (LONG)(slides ? min(at + w, x + room) : at + w), (LONG)(y + th)};
        if (r.right > r.left) g_tabs[i] = r;   // what is cut off cannot be clicked
        at += w + gap;
    }
    if (slides) g.ResetClip();
    cap(g, s, slides ? g_c.tabsRight * s + (91 - 76) * s : x + total + (91 - 76) * s, cy, pad ? (g_ps ? L"R1" : L"RB") : L"E", head, g_cap[1]);
}

// The controls of the game's lists, at the right of a row. `x` is in 1080p units from the window's left, `s` scales to pixels.
// A slider, as the game draws it (measured at 1080p, in pixels): a bar 13.5 tall with a 1.5 outline, the share up to the handle in pink, and a
// pink handle 6 wide and 21 tall whose outline is 1.5 above and below, 1.7 at the left and 2.1 at the right. The number comes after it.
void slider(Graphics& g, double s, double y, double rowH, int value, int top, bool on, bool enabled, const FontFamily& seg, RECT& hit) {
    double cy = y + rowH / 2, th = 13.5;
    BYTE fade = enabled ? 255 : 110;
    // The game's edges are smooth: its shapes sit on fractions of a pixel, which a hard-edged fill would round to whole pixels.
    SmoothingMode smoothing = g.GetSmoothingMode();
    PixelOffsetMode offset = g.GetPixelOffsetMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    RectF track((REAL)(g_c.trackX * s), (REAL)((cy - th / 2) * s), (REAL)(kTrackW * s), (REAL)(th * s));
    double edge = 1.5 * s, fill = kTrackW * value / (double)max(1, top);
    SolidBrush rim(Color(fade, 32, 32, 44));
    g.FillRectangle(&rim, track);   // the outline is the bar itself, with the inside filled over it
    RectF inner(track.X + (REAL)edge, track.Y + (REAL)edge, track.Width - (REAL)(2 * edge), track.Height - (REAL)(2 * edge));
    SolidBrush rail(on ? Color(fade, 209, 196, 210) : Color(fade, 143, 118, 147));   // selected: what the game gets from white at a quarter over its backdrop (the page is partly see-through, so it is painted opaque)
    g.FillRectangle(&rail, inner);
    SolidBrush pink(Color(fade, 253, 138, 180));
    g.FillRectangle(&pink, inner.X, inner.Y, (REAL)max(0.0, fill * s - edge), inner.Height);
    double hx = (g_c.trackX + fill - 3.2) * s, hy = (cy - 10.75) * s;   // the handle's top left corner
    SolidBrush outline(Color(fade, 10, 0, 3));
    g.FillRectangle(&outline, (REAL)hx, (REAL)hy, (REAL)(5.95 * s), (REAL)(21 * s));
    g.FillRectangle(&pink, (REAL)(hx + 1.7 * s), (REAL)(hy + 1.5 * s), (REAL)(2.15 * s), (REAL)(18 * s));
    g.SetSmoothingMode(smoothing);
    g.SetPixelOffsetMode(offset);
    Font num(&seg, (REAL)(26 * s), FontStyleRegular, UnitPixel);
    StringFormat mid;
    mid.SetAlignment(StringAlignmentCenter);
    mid.SetLineAlignment(StringAlignmentCenter);
    SolidBrush ink(on ? Color(fade, 28, 24, 40) : Color(fade, 230, 230, 230));
    wchar_t text[8];
    swprintf(text, 8, L"%d", value);
    g.DrawString(text, -1, &num, RectF((REAL)((g_c.valueX - 30) * s), (REAL)(y * s), (REAL)(60 * s), (REAL)(rowH * s)), &mid, &ink);
    hit = {(LONG)((g_c.trackX - 8) * s), (LONG)(y * s), (LONG)((g_c.trackX + kTrackW + 8) * s), (LONG)((y + rowH) * s)};
}

// A switch: the word for its state, then a pill with a round knob: at the left and plain when off, at the right on pink when on.
void toggle(Graphics& g, double s, double y, double rowH, int value, const std::wstring& word, bool on, bool enabled, const FontFamily& seg) {
    double cy = y + rowH / 2;
    BYTE fade = enabled ? 255 : 110;
    Font font(&seg, (REAL)(25 * s), FontStyleRegular, UnitPixel);
    StringFormat rightAlign;
    rightAlign.SetAlignment(StringAlignmentFar);
    rightAlign.SetLineAlignment(StringAlignmentCenter);
    SolidBrush ink(on ? Color(fade, 28, 24, 40) : Color(fade, 230, 230, 230));
    g.DrawString(word.c_str(), -1, &font, RectF((REAL)((g_c.switchX - 200) * s), (REAL)(y * s), (REAL)(188 * s), (REAL)(rowH * s)), &rightAlign, &ink);
    double x = g_c.switchX, w = kSwitchW, h = kSwitchH;
    GraphicsPath pill;
    roundRect(pill, x * s, (cy - h / 2) * s, w * s, h * s, h / 2 * s);
    SolidBrush body(value ? Color(fade, 253, 138, 180) : on ? Color(fade, 250, 250, 250) : Color(fade, 151, 121, 153));
    g.FillPath(&body, &pill);
    Pen rim(Color(fade, 52, 40, 62), (REAL)max(1.0, 2 * s));
    Pen edge(value || on ? Color(fade, 52, 40, 62) : Color(fade, 207, 194, 208), (REAL)max(1.0, 2 * s));
    g.DrawPath(&edge, &pill);
    double k = h - 10, kx = value ? x + w - 5 - k : x + 5;
    SolidBrush knob(Color(fade, 255, 255, 255));
    g.FillEllipse(&knob, (REAL)(kx * s), (REAL)((cy - k / 2) * s), (REAL)(k * s), (REAL)(k * s));
    g.DrawEllipse(&rim, (REAL)(kx * s), (REAL)((cy - k / 2) * s), (REAL)(k * s), (REAL)(k * s));
}

// A choice: the option's name, then "n / count" and an arrow at each side.
void choice(Graphics& g, double s, double y, double rowH, int value, int count, const std::wstring& word, bool on, bool enabled, const FontFamily& seg, RECT& prev, RECT& next, bool compact = false) {
    double cy = y + rowH / 2;
    BYTE fade = enabled ? 255 : 110;
    Font font(&seg, (REAL)(25 * s), FontStyleRegular, UnitPixel);
    StringFormat rightAlign, mid;
    rightAlign.SetAlignment(StringAlignmentFar);
    rightAlign.SetLineAlignment(StringAlignmentCenter);
    mid.SetLineAlignment(StringAlignmentCenter);
    mid.SetFormatFlags(StringFormatFlagsNoWrap);
    SolidBrush ink(on ? Color(fade, 28, 24, 40) : Color(fade, 230, 230, 230)), faint(on ? Color(fade, 98, 84, 108) : Color((BYTE)(fade * 190 / 255), 214, 196, 216));
    double compactLeft = 0, compactRight = 0;
    if (compact) {
        // Center the value and place each arrow the same distance from
        // its measured edge. All coordinates scale with the menu.
        RectF bounds;
        g.MeasureString(word.c_str(), -1, &font, PointF(0, 0), &bounds);
        double center = (g_c.nextX - 92) * s;
        double half = bounds.Width / 2;
        compactLeft = center - half - 18 * s;
        compactRight = center + half + 18 * s;
        g.DrawString(word.c_str(), -1, &font,
            RectF((REAL)(center - half - 2 * s), (REAL)(y * s),
                  (REAL)(bounds.Width + 4 * s), (REAL)(rowH * s)), &mid, &ink);
    } else {
        g.DrawString(word.c_str(), -1, &font, RectF((REAL)((g_c.textRight - 300) * s), (REAL)(y * s), (REAL)(300 * s), (REAL)(rowH * s)), &rightAlign, &ink);
        std::wstring n = std::to_wstring(value + 1), of = L"/ " + std::to_wstring(count);
        g.DrawString(n.c_str(), -1, &font, RectF((REAL)(g_c.countX * s), (REAL)(y * s), (REAL)(40 * s), (REAL)(rowH * s)), &mid, &ink);
        g.DrawString(of.c_str(), -1, &font, RectF((REAL)((g_c.countX + 30) * s), (REAL)(y * s), (REAL)(70 * s), (REAL)(rowH * s)), &mid, &faint);
    }
    Pen arrow(on ? Color(fade, 28, 24, 40) : Color(fade, 230, 230, 230), (REAL)(2.0 * s));
    arrow.SetStartCap(LineCapRound); arrow.SetEndCap(LineCapRound); arrow.SetLineJoin(LineJoinRound);
    for (int side = -1; side <= 1; side += 2) {
        double ax = compact ? (side < 0 ? compactLeft : compactRight)
                            : (side < 0 ? g_c.prevX : g_c.nextX) * s;
        double d = 9 * s;
        PointF pts[3] = {PointF((REAL)(ax - side * d * 0.5), (REAL)(cy * s - d)), PointF((REAL)(ax + side * d * 0.5), (REAL)(cy * s)), PointF((REAL)(ax - side * d * 0.5), (REAL)(cy * s + d))};
        g.DrawLines(&arrow, pts, 3);
        RECT r = {(LONG)(ax - 16 * s), (LONG)(y * s), (LONG)(ax + 16 * s), (LONG)((y + rowH) * s)};
        (side < 0 ? prev : next) = r;
    }
}

// A radio: a circle at the right, with a pink dot in it when it is the chosen one.
void radio(Graphics& g, double s, double y, double rowH, int value, bool on, bool enabled) {
    double cy = y + rowH / 2, r = 16;
    BYTE fade = enabled ? 255 : 110;
    RectF ring((REAL)((g_c.radioX - r) * s), (REAL)((cy - r) * s), (REAL)(2 * r * s), (REAL)(2 * r * s));
    Pen rim(on ? Color((BYTE)(fade * 70 / 255), 20, 10, 30) : Color((BYTE)(fade * 70 / 255), 255, 255, 255), (REAL)(2 * s));
    g.DrawEllipse(&rim, ring);
    double d = 10.5;
    RectF dot((REAL)((g_c.radioX - d) * s), (REAL)((cy - d) * s), (REAL)(2 * d * s), (REAL)(2 * d * s));
    if (value) {
        SolidBrush pink(Color(fade, 253, 138, 180));
        g.FillEllipse(&pink, dot);
    }
    Pen edge(Color(fade, 36, 34, 48), (REAL)max(1.0, 1.5 * s));
    g.DrawEllipse(&edge, dot);
}

void renderPage(Bitmap& bmp, int w, int h, double s, const vp::mods_menu::page::View& v, vp::Device device) {
    using vp::mods_menu::page::Kind;
    fit(vp::layered::frameOf(w, h, s));
    Graphics g(&bmp);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);
    if (Bitmap* back = backdropFor(w, h, s)) g.DrawImage(back, 0, 0, w, h);

    const FontFamily& head = vp::ui::headingFamily();
    FontFamily seg(L"Segoe UI");
    SolidBrush white(Color(255, 249, 249, 249)), body(Color(255, 196, 179, 195)), dark(Color(255, 28, 24, 40)), plain(Color(255, 230, 230, 230)), dim(Color(255, 160, 132, 164));
    StringFormat left;
    left.SetLineAlignment(StringAlignmentCenter);
    left.SetFormatFlags(StringFormatFlagsNoWrap | StringFormatFlagsNoClip);
    auto upper = [](std::wstring t) { CharUpperBuffW(t.data(), (DWORD)t.size()); return t; };
    auto S = [&](double x) { return (REAL)(x * s); };

    Font titleFont(&head, S(38), FontStyleRegular, UnitPixel);
    g.DrawString(upper(v.title).c_str(), -1, &titleFont, RectF(S(g_c.left), S(26), S(900), S(50)), &left, &white);
    tabBar(g, s, v, device);

    // The settings of the selected mod, in the game's list style: a heading opens a group, the selected row is the game's white bar
    // fading to lilac, the others have a thin rule under them. A long list scrolls to keep the selected row (and the heading above
    // it) in view, with a thin bar at its right.
    Font sectionFont(&head, S(36), FontStyleRegular, UnitPixel), rowFont(&seg, S(25), FontStyleRegular, UnitPixel);
    std::vector<double> top(v.items.size());   // each item's top, from the list's start
    double total = 0;
    for (size_t i = 0; i < v.items.size(); i++) { top[i] = total; total += v.items[i].kind == Kind::Heading ? kHeadingH : kRowH; }
    double view = kListBottom - kListTop;
    if (v.selected >= 0 && v.selected < (int)v.items.size()) {
        double from = top[v.selected] - (v.selected > 0 && v.items[v.selected - 1].kind == Kind::Heading ? kHeadingH : 0), to = top[v.selected] + kRowH;
        if (from < g_scroll) g_scroll = from;
        if (to > g_scroll + view) g_scroll = to - view;
    }
    g_scroll = max(0.0, min(g_scroll, max(0.0, total - view)));
    g.SetClip(RectF(0, S(kClipTop), (REAL)w, S(kListBottom - kClipTop)));
    g_rows.clear(); g_tracks.clear(); g_prevs.clear(); g_nexts.clear(); g_rowIndex.clear(); g_acts.clear();
    int settings = 0, place = 0;
    for (size_t i = 0; i < v.items.size(); i++) {
        const auto& it = v.items[i];
        double y = kListTop + top[i] - g_scroll;
        if (it.kind == Kind::Heading) {
            g.DrawString(upper(it.name).c_str(), -1, &sectionFont, RectF(S(g_c.left), S(y + kHeadingText - 24), S(g_c.listW), S(48)), &left, &white);
            continue;
        }
        settings++;
        if ((int)i == v.selected) place = settings;
        bool on = (int)i == v.selected;
        BYTE fade = it.enabled ? 255 : 110;
        if (on) {
            LinearGradientBrush bar(PointF(S(g_c.left), 0), PointF(S(g_c.left + g_c.listW), 0), Color(255, 249, 249, 249), Color(255, 162, 132, 162));
            Color mid[3] = {Color(255, 249, 249, 249), Color(255, 243, 241, 243), Color(255, 162, 132, 162)};
            REAL pos[3] = {0.0f, 0.62f, 1.0f};
            bar.SetInterpolationColors(mid, pos, 3);
            g.FillRectangle(&bar, S(g_c.left), S(y), S(g_c.listW), S(kRowH));
        } else {
            Pen rule(Color(255, 124, 97, 131), (REAL)max(1.0, s));
            g.DrawLine(&rule, S(g_c.left), S(y + kRowH), S(g_c.left + g_c.listW * 0.97), S(y + kRowH));
        }
        SolidBrush ink(on ? Color(fade, 28, 24, 40) : Color(fade, 230, 230, 230));
        g.DrawString(it.name.c_str(), -1, &rowFont, RectF(S(g_c.left + 17), S(y), S(600), S(kRowH)), &left, &ink);
        RECT track = {}, prev = {}, next = {};
        LONG act = 0;
        switch (it.kind) {
        case Kind::Slider: slider(g, s, y, kRowH, it.value, it.max, on, it.enabled, seg, track); break;
        case Kind::Toggle: toggle(g, s, y, kRowH, it.value, it.text, on, it.enabled, seg); act = (LONG)((g_c.switchX - 160) * s); break;
        case Kind::Choice: choice(g, s, y, kRowH, it.value, it.max, it.text, on, it.enabled, seg, prev, next, it.compactChoice); act = (LONG)(g_c.textRight * s) - 200; break;
        case Kind::Radio: radio(g, s, y, kRowH, it.value, on, it.enabled); act = (LONG)(g_c.left * s); break;
        default: break;
        }
        if (it.enabled) {
            g_rows.push_back({(LONG)(g_c.left * s), (LONG)(y * s), (LONG)((g_c.left + g_c.listW) * s), (LONG)((y + kRowH) * s)});
            g_tracks.push_back(track); g_prevs.push_back(prev); g_nexts.push_back(next);
            g_rowIndex.push_back((int)i); g_acts.push_back(act);
        }
    }
    g.ResetClip();
    if (total > view) {   // the thin bar at the list's right: the thumb is the share of the list in view
        SolidBrush trackBrush(Color(255, 96, 60, 103)), thumb(Color(255, 142, 104, 142));
        double bh = view - 40;
        g.FillRectangle(&trackBrush, S(g_c.barX), S(kListTop + 33), S(6), S(bh));
        g.FillRectangle(&thumb, S(g_c.barX), S(kListTop + 33 + bh * g_scroll / total), S(6), S(bh * view / total));
    }
    if (settings > 0) {   // the place in the list, at the bottom left: "2 / 5", the total dimmer
        Font count(&head, S(30), FontStyleRegular, UnitPixel);
        std::wstring a = std::to_wstring(place), b = L" / " + std::to_wstring(settings);
        RectF box;
        g.MeasureString(a.c_str(), -1, &count, PointF(0, 0), StringFormat::GenericTypographic(), &box);
        g.DrawString(a.c_str(), -1, &count, RectF(S(g_c.left), S(862), S(200), S(46)), &left, &white);
        g.DrawString(b.c_str(), -1, &count, RectF(S(g_c.left) + box.Width + S(2), S(862), S(200), S(46)), &left, &dim);
    }

    // The note on the selected setting: its name with the pink rule under it, then its text.
    Font detailHead(&head, S(40), FontStyleRegular, UnitPixel), text(&seg, S(25), FontStyleRegular, UnitPixel);
    g.DrawString(upper(v.detailTitle).c_str(), -1, &detailHead, RectF(S(g_c.panelX), S(184), S(g_c.panelW), S(56)), &left, &white);
    LinearGradientBrush rule(PointF(S(g_c.panelX), 0), PointF(S(g_c.panelX + g_c.panelW + 40), 0), Color(255, 182, 101, 149), Color(0, 182, 101, 149));
    g.FillRectangle(&rule, S(g_c.panelX), S(242), S(g_c.panelW + 40), (REAL)max(2.0, 2 * s));
    g.DrawString(v.detailText.c_str(), -1, &text, RectF(S(g_c.panelX), S(268), S(g_c.panelW), S(300)), nullptr, &body);

    // The prompts, the back one at the rightAlign right as in the game's screens.
    double at = g_c.footerRight * s;
    g_restore = g_back = RECT{};
    at = vp::ui::prompt(g, at, kFooterY * s, s, v.back.c_str(), false, device, g_ps, g_back) - 26 * s;
    vp::ui::prompt(g, at, kFooterY * s, s, v.restore.c_str(), false, device, g_ps, g_restore, true);
}
}  // namespace

namespace vp::mods_menu::page {
bool init() {
    if (g_win.hwnd) return true;
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdip, &in, nullptr) != Ok) return false;
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"VicePatchModsPage";
    RegisterClassW(&wc);
    g_win.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"VicePatchModsPage", L"Vice Patch", WS_POPUP, 0, 0, 1, 1,
                                 nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    return g_win.hwnd != nullptr;
}

bool visible() { return g_win.shown; }

void show(HWND game, const View& v, Device device) {
    int x, y, w, h;
    double s;
    if (!layered::place(game, 0, 0, 0, 0, true, x, y, w, h, s) || w < 200 || h < 200) return;
    // The pointer stays hidden through the short flips between pad and mouse that a stick can cause, and comes back only after the
    // mouse has been the last input for a moment.
    static ULONGLONG mouseSince;
    if (device == Device::Pad) { g_padInUse = true; mouseSince = 0; }
    else if (!mouseSince) mouseSince = GetTickCount64();
    else if (GetTickCount64() - mouseSince > 400) g_padInUse = false;
    if (g_padInUse && g_win.shown) SetCursor(nullptr);
    bool ps = lastPadIsPlayStation();
    if (ps != g_ps) { g_ps = ps; g_win.key.clear(); }
    if (!g_win.shown || g_win.x != x || g_win.y != y || g_win.w != w || g_win.h != h) {
        SetWindowPos(g_win.hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_win.key.clear();
    }
    g_win.x = x; g_win.y = y; g_win.w = w; g_win.h = h;
    // The game raises its own window now and then and would end up over the page: if one of its windows is above it, the page goes back on top.
    if (g_win.shown) {
        DWORD pid = GetCurrentProcessId();
        for (HWND o = GetWindow(g_win.hwnd, GW_HWNDPREV); o; o = GetWindow(o, GW_HWNDPREV)) {
            DWORD owner = 0;
            GetWindowThreadProcessId(o, &owner);
            if (owner != pid || !IsWindowVisible(o)) continue;
            SetWindowPos(g_win.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            break;
        }
    }
    std::wstring key = std::to_wstring(h) + L"|" + std::to_wstring((int)device) + std::to_wstring((int)ps) + L"|" + std::to_wstring(v.selected) + L"|" + std::to_wstring(v.tab) + L"|" +
                       v.title + L"|" + v.detailTitle + L"|" + v.detailText + L"|" + v.restore + L"|" + v.back;
    for (const std::wstring& t : v.tabs) key += L"|" + t;
    for (const Item& i : v.items) key += L"|" + i.name + L"~" + i.text + L"~" + std::to_wstring(i.value) + std::to_wstring((int)i.kind) + std::to_wstring(i.enabled);
    if (key != g_win.key) {
        Bitmap bmp(w, h, PixelFormat32bppPARGB);
        renderPage(bmp, w, h, s, v, device);
        layered::blit(g_win, bmp);
        g_win.key = key;
    }
    g_win.shown = true;
}

void hide() {
    if (g_win.shown) ShowWindow(g_win.hwnd, SW_HIDE);
    g_win.shown = false;
    g_click = Click::None;
}

Click click(int& index, int& value) {
    Click c = g_click;
    g_click = Click::None;
    index = g_index;
    value = g_value;
    return c;
}
}  // namespace vp::mods_menu::page
