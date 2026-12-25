// What the mod's transparent windows over the game share: where a part of the game's 1080p layout falls on screen, and putting a
// bitmap in a layered window. Include after <algorithm> with `using std::max; using std::min;`, which GDI+'s headers need.
#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <algorithm>
#include <cmath>
#include <string>

namespace vp::layered {
constexpr double kRefW = 1920, kRefH = 1080;
constexpr double kMaxAspect = 2560.0 / 1080;   // the page's content gets at most the width of a 21:9 window

// Where the page's layout falls in a window of w x h pixels, with `s` the scale of text, icons and lines (the height over 1080). The
// layout is drawn for 1920 units across: a place `x` of it is that share of the content's width, and the content is the window's
// width, centred when the window is wider than 21:9. Sizes of text and icons keep to `s`, so nothing is stretched.
struct Frame {
    double s, cx, ox;   // cx: pixels per horizontal unit
    double u(double x) const { return (ox + x * cx) / s; }   // a place across, in units of `s` (what the drawing code multiplies by s)
    double uw(double x) const { return x * cx / s; }          // a width across, the same way
};
inline Frame frameOf(int w, int h, double s) {
    double cw = std::min<double>(w, kMaxAspect * h);
    return {s, cw / kRefW, (w - cw) / 2};
}

struct Win {
    HWND hwnd = nullptr;
    HWND game = nullptr;
    bool shown = false;
    bool stay = false;   // a status panel: it follows the game window and stays up when another window is in front
    int x = 0, y = 0, w = 0, h = 0;
    std::wstring key;   // what the bitmap shows; the bitmap is drawn again only when it changes
};

// The overlay windows are owned by the UI thread, which pumps messages even
// when a feature stops drawing. Hide topmost windows on foreground loss.
constexpr UINT_PTR kFocusTimer = 0x5650;
inline void CALLBACK focusTimer(HWND hwnd, UINT, UINT_PTR, DWORD) {
    auto win = static_cast<Win*>(GetPropW(hwnd, L"VicePatchFocusWindow"));
    if (!win) return;
    if (!win->game || IsIconic(win->game) || (!win->stay && GetForegroundWindow() != win->game)) {
        if (win->shown) ShowWindow(hwnd, SW_HIDE);
        win->shown = false;
    }
}
inline bool watchFocus(Win& win, HWND game) {
    if (!win.hwnd) return false;
    win.game = game;
    if (!GetPropW(win.hwnd, L"VicePatchFocusWindow")) {
        if (!SetPropW(win.hwnd, L"VicePatchFocusWindow", &win)) return false;
        if (!SetTimer(win.hwnd, kFocusTimer, 100, focusTimer)) {
            RemovePropW(win.hwnd, L"VicePatchFocusWindow");
            return false;
        }
    }
    if (!game || IsIconic(game) || (!win.stay && GetForegroundWindow() != game)) {
        if (win.shown) ShowWindow(win.hwnd, SW_HIDE);
        win.shown = false;
        return false;
    }
    return true;
}

// Makes `hwnd` an owned window of the game: it stays just above the game's window in the z-order, goes with it when it is
// minimized or covered, and is not on top of other programs while the game is in the background.
inline void own(HWND hwnd, HWND game) {
    if (!hwnd || !game || GetWindow(hwnd, GW_OWNER) == game) return;
    SetWindowLongPtrW(hwnd, GWLP_HWNDPARENT, reinterpret_cast<LONG_PTR>(game));
    SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

// Puts `bmp` in the window.
inline void blit(Win& win, Gdiplus::Bitmap& bmp, BYTE alpha = 255) {
    HBITMAP hbm = nullptr;
    bmp.GetHBITMAP(Gdiplus::Color(0, 0, 0, 0), &hbm);
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    HGDIOBJ old = SelectObject(mem, hbm);
    POINT src{0, 0};
    SIZE size{win.w, win.h};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(win.hwnd, screen, nullptr, &size, mem, &src, 0, &bf, ULW_ALPHA);
    SelectObject(mem, old); DeleteObject(hbm); DeleteDC(mem); ReleaseDC(nullptr, screen);
}

// The window's rectangle on screen, and the scale of the game's 1080p layout in its window. The game stretches its 1920x1080 layout
// to the window on each axis alone (on a 21:9 window its rows keep their 1080p width and get shorter), so a part of that layout is
// placed with the horizontal scale `sx` and the vertical `s`. Whatever is drawn on its own over the whole window uses `s` alone.
inline bool place(HWND game, double rx, double ry, double rw, double rh, bool fullWidth, int& x, int& y, int& w, int& h, double& s, double* sxOut = nullptr) {
    RECT cr;
    POINT origin{0, 0};
    if (!GetClientRect(game, &cr) || cr.bottom < 200) return false;
    ClientToScreen(game, &origin);
    s = cr.bottom / kRefH;
    double sx = cr.right / kRefW;
    if (sxOut) *sxOut = sx;
    x = origin.x + (int)std::lround(rx * sx);
    y = origin.y + (int)std::lround(ry * s);
    w = fullWidth ? cr.right - (int)std::lround(rx * sx) : (int)std::lround(rw * sx);
    h = fullWidth ? cr.bottom - (int)std::lround(ry * s) : (int)std::lround(rh * s);
    return true;
}
}  // namespace vp::layered
