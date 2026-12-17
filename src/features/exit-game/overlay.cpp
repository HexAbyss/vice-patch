#define NOMINMAX
#include <algorithm>
using std::max;   // GDI+'s headers want these two names, and NOMINMAX keeps the macros away
using std::min;
#include "overlay.h"
#include "shared/pad.h"
#include <gdiplus.h>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

using namespace Gdiplus;
using vp::Device;
namespace strings = vp::exit_game::strings;

namespace {
// The pause menu's layout at 1080p: rows 64 px high and 72 px apart, the game's six and ours as the seventh, and the panel the
// game puts at the bottom of its screens for a question (the save and load dialogs).
constexpr double kRowX = 32, kRowW = 480, kRowH = 64, kRowStep = 72, kFirstRowY = 216, kRefH = 1080, kPanelY = 757;
constexpr int kRows = 7;

struct Win {
    HWND hwnd = nullptr;
    bool shown = false;
    int x = 0, y = 0, w = 0, h = 0, alpha = -1;
    std::wstring key;   // what the bitmap shows; the bitmap is drawn again only when it changes
};
Win g_list, g_dlg;
ULONG_PTR g_gdip;
int g_dlgClick;
bool g_ps;   // the pad is a PlayStation one: its prompts are shapes, an Xbox pad's are letters
bool g_padInUse;   // the panel was opened from a pad, so the pointer stays hidden over it
RECT g_yes, g_no;   // the prompts of the panel, in the panel's own coordinates

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    bool dialog = GetWindowLongPtrW(h, GWLP_USERDATA) == 2;
    switch (m) {
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_LBUTTONDOWN:
        if (dialog) {
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            if (PtInRect(&g_yes, p)) g_dlgClick = 1;
            else if (PtInRect(&g_no, p)) g_dlgClick = 2;
        }
        return 0;
    case WM_SETCURSOR: SetCursor(g_padInUse ? nullptr : LoadCursor(nullptr, IDC_ARROW)); return TRUE;
    }
    return DefWindowProcW(h, m, w, l);
}

HWND makeWindow(LONG_PTR kind) {
    // The row is click-through: it takes no input of its own, so it has no shape of its own until it is selected.
    DWORD ex = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | (kind == 1 ? WS_EX_TRANSPARENT : 0);
    HWND h = CreateWindowExW(ex, L"VicePatchOverlay", L"Vice Patch",
                             WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (h) SetWindowLongPtrW(h, GWLP_USERDATA, kind);
    return h;
}

// Puts `bmp` in the window, at constant alpha `alpha` on top of its own.
void blit(Win& win, Bitmap& bmp, int alpha) {
    HBITMAP hbm = nullptr;
    bmp.GetHBITMAP(Color(0, 0, 0, 0), &hbm);
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    HGDIOBJ old = SelectObject(mem, hbm);
    POINT src{0, 0};
    SIZE size{win.w, win.h};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(win.hwnd, screen, nullptr, &size, mem, &src, 0, &bf, ULW_ALPHA);
    SelectObject(mem, old); DeleteObject(hbm); DeleteDC(mem); ReleaseDC(nullptr, screen);
}

void setAlpha(Win& win, int alpha) {
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(win.hwnd, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &bf, ULW_ALPHA);
}

// The window's rectangle on screen, and the scale of the game's 1080p layout in its window.
bool place(HWND game, double rx, double ry, double rw, double rh, bool fullWidth, int& x, int& y, int& w, int& h, double& s) {
    RECT cr;
    POINT origin{0, 0};
    if (!GetClientRect(game, &cr) || cr.bottom < 200) return false;
    ClientToScreen(game, &origin);
    s = cr.bottom / kRefH;
    x = origin.x + (int)std::lround(rx * s);
    y = origin.y + (int)std::lround(ry * s);
    w = fullWidth ? cr.right - (int)std::lround(rx * s) : (int)std::lround(rw * s);
    h = fullWidth ? cr.bottom - (int)std::lround(ry * s) : (int)std::lround(rh * s);
    return true;
}

// The game's condensed heading font is not on Windows; Bahnschrift's condensed cuts are the closest.
const FontFamily& headingFamily() {
    static FontFamily a(L"Bahnschrift SemiBold Condensed"), b(L"Bahnschrift Condensed"), c(L"Arial Narrow"), d(L"Segoe UI");
    return a.IsAvailable() ? a : b.IsAvailable() ? b : c.IsAvailable() ? c : d;
}

// The exit icon: a bracket with an arrow leaving it, a 28 px mark inside the row's 64 px, in 1080p units.
void drawIcon(Graphics& g, double s, const Color& ink) {
    Pen pen(ink, (REAL)(2.2 * s));
    pen.SetLineJoin(LineJoinRound); pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
    auto P = [&](double x, double y) { return PointF((REAL)(x * s), (REAL)(y * s)); };
    PointF bracket[] = {P(28, 20), P(18, 20), P(18, 44), P(28, 44)}, shaft[] = {P(24, 32), P(46, 32)}, head[] = {P(40, 26), P(46, 32), P(40, 38)};
    g.DrawLines(&pen, bracket, 4); g.DrawLines(&pen, shaft, 2); g.DrawLines(&pen, head, 3);
}

// One row at (0, 0) of the graphics' own coordinates; the selected one is drawn as the game draws its selected row.
void renderRow(Graphics& g, int w, int h, double s, const wchar_t* text, bool selected) {
    Color ink = selected ? Color(255, 28, 28, 38) : Color(255, 255, 255, 255);
    if (selected) {   // white fading to grey
        LinearGradientBrush grad(Point(0, 0), Point(w, 0), Color(255, 255, 255, 255), Color(255, 110, 110, 122));
        Color mid[3] = {Color(255, 255, 255, 255), Color(255, 235, 235, 240), Color(255, 110, 110, 122)};
        REAL pos[3] = {0.0f, 0.35f, 1.0f};
        grad.SetInterpolationColors(mid, pos, 3);
        g.FillRectangle(&grad, 0, 0, w, h);
    }
    drawIcon(g, s, ink);
    FontFamily fam(L"Segoe UI");
    Font font(&fam, (REAL)(25 * s), FontStyleRegular, UnitPixel);
    StringFormat fmt;
    fmt.SetLineAlignment(StringAlignmentCenter);
    fmt.SetFormatFlags(StringFormatFlagsNoWrap);
    SolidBrush brush(ink);
    g.DrawString(text, -1, &font, RectF((REAL)(57 * s), 0, (REAL)(w - 57 * s), (REAL)h), &fmt, &brush);
}

// One prompt of the bottom bar: its label, then the button's picture (a pad button or a key).
// Drawn from `right` leftwards; returns its left edge and sets `hit` to the area that answers a click.
double prompt(Graphics& g, double right, double cy, double s, const wchar_t* label, bool yes, Device device, RECT& hit) {
    std::wstring up = label;
    CharUpperBuffW(up.data(), (DWORD)up.size());
    const FontFamily& fam = headingFamily();
    Font font(&fam, (REAL)(27 * s), FontStyleRegular, UnitPixel);
    SolidBrush white(Color(255, 255, 255, 255)), dark(Color(255, 31, 31, 45));

    double gw;
    if (device == Device::Pad) {
        gw = 29 * s;
        double x = right - gw, y = cy - gw / 2;
        g.FillEllipse(&white, (REAL)x, (REAL)y, (REAL)gw, (REAL)gw);
        Pen pen(Color(255, 31, 31, 45), (REAL)(3 * s));
        pen.SetStartCap(LineCapRound); pen.SetEndCap(LineCapRound);
        double mx = x + gw / 2, my = cy, r = 6.5 * s;
        if (!g_ps) {   // Xbox: the button's letter, A to confirm and B to go back
            FontFamily seg(L"Segoe UI");
            Font letter(&seg, (REAL)(19 * s), FontStyleBold, UnitPixel);
            StringFormat mid;
            mid.SetAlignment(StringAlignmentCenter); mid.SetLineAlignment(StringAlignmentCenter);
            SolidBrush ink(Color(255, 31, 31, 45));
            g.DrawString(yes ? L"A" : L"B", -1, &letter, RectF((REAL)x, (REAL)y, (REAL)gw, (REAL)gw), &mid, &ink);
        } else if (yes) {   // cross: the pad's confirm button
            g.DrawLine(&pen, (REAL)(mx - r), (REAL)(my - r), (REAL)(mx + r), (REAL)(my + r));
            g.DrawLine(&pen, (REAL)(mx - r), (REAL)(my + r), (REAL)(mx + r), (REAL)(my - r));
        } else {     // circle: the pad's back button
            g.DrawEllipse(&pen, (REAL)(mx - r - 1 * s), (REAL)(my - r - 1 * s), (REAL)(2 * r + 2 * s), (REAL)(2 * r + 2 * s));
        }
    } else {
        FontFamily seg(L"Segoe UI");
        Font keyFont(&seg, (REAL)(17 * s), FontStyleBold, UnitPixel);
        const wchar_t* key = yes ? L"Enter" : L"Esc";
        RectF box;
        g.MeasureString(key, -1, &keyFont, PointF(0, 0), &box);
        gw = std::max(32.0 * s, box.Width + 18 * s);
        double x = right - gw, h = 30 * s, y = cy - h / 2;
        Pen pen(Color(255, 255, 255, 255), (REAL)(2 * s));
        GraphicsPath path;
        double rad = 6 * s;
        path.AddArc((REAL)x, (REAL)y, (REAL)(2 * rad), (REAL)(2 * rad), 180, 90);
        path.AddArc((REAL)(x + gw - 2 * rad), (REAL)y, (REAL)(2 * rad), (REAL)(2 * rad), 270, 90);
        path.AddArc((REAL)(x + gw - 2 * rad), (REAL)(y + h - 2 * rad), (REAL)(2 * rad), (REAL)(2 * rad), 0, 90);
        path.AddArc((REAL)x, (REAL)(y + h - 2 * rad), (REAL)(2 * rad), (REAL)(2 * rad), 90, 90);
        path.CloseFigure();
        g.DrawPath(&pen, &path);
        StringFormat mid;
        mid.SetAlignment(StringAlignmentCenter); mid.SetLineAlignment(StringAlignmentCenter);
        g.DrawString(key, -1, &keyFont, RectF((REAL)x, (REAL)y, (REAL)gw, (REAL)h), &mid, &white);
    }
    RectF box;
    g.MeasureString(up.c_str(), -1, &font, PointF(0, 0), &box);
    double tw = box.Width - 8 * s;   // MeasureString pads the ends
    double tx = right - gw - 10 * s - tw;
    StringFormat fmt;
    fmt.SetLineAlignment(StringAlignmentCenter);
    fmt.SetFormatFlags(StringFormatFlagsNoWrap | StringFormatFlagsNoClip);
    g.DrawString(up.c_str(), -1, &font, RectF((REAL)(tx - 4 * s), (REAL)(cy - 20 * s), (REAL)(tw + 16 * s), (REAL)(40 * s)), &fmt, &white);
    hit = {(LONG)(tx - 14 * s), (LONG)(cy - 26 * s), (LONG)(right + 14 * s), (LONG)(cy + 26 * s)};
    return tx;
}

void renderDialog(Bitmap& bmp, int w, int h, double s, const strings::Text& t, Device device) {
    Graphics g(&bmp);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);
    g.Clear(Color(255, 31, 31, 45));
    Pen line(Color(255, 78, 70, 96), (REAL)std::max(1.0, s));
    g.DrawLine(&line, 0, 0, w, 0);

    // The heading, with the pink rule under it.
    std::wstring title = t.title;
    CharUpperBuffW(title.data(), (DWORD)title.size());
    Font head(&headingFamily(), (REAL)(52 * s), FontStyleRegular, UnitPixel);
    SolidBrush white(Color(255, 255, 255, 255));
    StringFormat left;
    left.SetLineAlignment(StringAlignmentCenter);
    left.SetFormatFlags(StringFormatFlagsNoWrap);
    g.DrawString(title.c_str(), -1, &head, RectF((REAL)(67 * s), (REAL)(61 * s), (REAL)(w - 134 * s), (REAL)(80 * s)), &left, &white);
    LinearGradientBrush rule(PointF((REAL)(66 * s), 0), PointF((REAL)(720 * s), 0), Color(255, 240, 110, 160), Color(0, 240, 110, 160));
    g.FillRectangle(&rule, (REAL)(66 * s), (REAL)(144 * s), (REAL)(654 * s), (REAL)(std::max(2.0, 2 * s)));

    FontFamily body(L"Segoe UI");
    Font bodyFont(&body, (REAL)(27 * s), FontStyleRegular, UnitPixel);
    SolidBrush text(Color(255, 236, 236, 242));
    g.DrawString(t.body, -1, &bodyFont, RectF((REAL)(67 * s), (REAL)(170 * s), (REAL)(std::min(w - 134 * s, 940 * s)), (REAL)(110 * s)), nullptr, &text);

    // The bottom bar: "yes" then "no", at the right as in the game's other questions.
    double cy = (1031 - kPanelY) * s, right = w - 49 * s;
    double x = prompt(g, right, cy, s, t.no, false, device, g_no);
    prompt(g, x - 26 * s, cy, s, t.yes, true, device, g_yes);
}

std::wstring keyOf(const wchar_t* a, double b, double c) {
    wchar_t buf[64];
    swprintf(buf, 64, L"%.3f|%.3f|", b, c);
    return std::wstring(buf) + a;
}
}  // namespace

namespace vp::exit_game::overlay {
bool init() {
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdip, &in, nullptr) != Ok) return false;
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"VicePatchOverlay";
    RegisterClassW(&wc);
    g_list.hwnd = makeWindow(1);
    g_dlg.hwnd = makeWindow(2);
    return g_list.hwnd && g_dlg.hwnd;   // both show in screenshots: the row sits below the game's own, where the selection probe does not look
}

// Our row, in the seventh place under the game's six. It has no background of its own: unselected it is just the icon and the
// text over the game's panel, selected it is the game's white bar.
void listShow(HWND game, const strings::Text& t, bool selected) {
    int x, y, w, h;
    double s;
    if (!place(game, kRowX, kFirstRowY + kRowStep * (kRows - 1), kRowW, kRowH, false, x, y, w, h, s) || w < 50 || h < 20) return;
    wchar_t buf[96];
    swprintf(buf, 96, L"%.3f|%d|%d|", s, selected, w);
    std::wstring key = std::wstring(buf) + t.row;
    if (!g_list.shown || g_list.x != x || g_list.y != y || g_list.w != w || g_list.h != h) {
        SetWindowPos(g_list.hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_list.key.clear();
    }
    g_list.x = x; g_list.y = y; g_list.w = w; g_list.h = h;
    if (key != g_list.key) {
        Bitmap bmp(w, h, PixelFormat32bppPARGB);
        {
            Graphics g(&bmp);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetTextRenderingHint(TextRenderingHintAntiAlias);
            renderRow(g, w, h, s, t.row, selected);
        }
        blit(g_list, bmp, 255);
        g_list.key = key;
    }
    g_list.shown = true;
}

void listHide() {
    if (g_list.shown) ShowWindow(g_list.hwnd, SW_HIDE);
    g_list.shown = false;
}

bool rowContains(HWND game, POINT screen) {
    int x, y, w, h;
    double s;
    return place(game, kRowX, kFirstRowY + kRowStep * (kRows - 1), kRowW, kRowH, false, x, y, w, h, s) &&
           screen.x >= x && screen.x < x + w && screen.y >= y && screen.y < y + h;
}

void dialogShow(HWND game, const strings::Text& t, Device device) {
    int x, y, w, h;
    double s;
    if (!place(game, 0, kPanelY, 0, 0, true, x, y, w, h, s)) return;
    g_padInUse = device == Device::Pad;
    bool ps = pad::playStation();
    if (ps != g_ps) { g_ps = ps; g_dlg.key.clear(); }
    if (!g_dlg.shown || g_dlg.x != x || g_dlg.y != y || g_dlg.w != w || g_dlg.h != h) {
        SetWindowPos(g_dlg.hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_dlg.key.clear();
    }
    g_dlg.x = x; g_dlg.y = y; g_dlg.w = w; g_dlg.h = h;
    std::wstring key = keyOf(t.title, s, (double)device);
    if (key != g_dlg.key) {
        Bitmap bmp(w, h, PixelFormat32bppPARGB);
        renderDialog(bmp, w, h, s, t, device);
        blit(g_dlg, bmp, 255);
        g_dlg.key = key;
    }
    g_dlg.shown = true;
}

void dialogHide() {
    if (g_dlg.shown) ShowWindow(g_dlg.hwnd, SW_HIDE);
    g_dlg.shown = false;
    g_dlgClick = 0;
}

int dialogClick() { int c = g_dlgClick; g_dlgClick = 0; return c; }
}  // namespace vp::exit_game::overlay
