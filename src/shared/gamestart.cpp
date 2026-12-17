#include "gamestart.h"
#include <cstdlib>
#include "shared/log.h"

namespace vp::gamestart {
namespace {
constexpr int kInk[3] = {32, 32, 44};          // the title screen's flat colour, as the game draws it
constexpr ULONGLONG kNoTitleMs = 60000;        // started without ever seeing it, this long after the window appeared

bool g_started, g_up;
ULONGLONG g_windowSince;

// The whole client area has one colour: nine points, the corners, the middle and the sides, all within a few levels of it.
bool flat(HWND game) {
    RECT rc;
    POINT origin{0, 0};
    if (!GetClientRect(game, &rc) || !ClientToScreen(game, &origin) || rc.right < 200 || rc.bottom < 200) return false;
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    bool ok = true;
    for (int i = 0; i < 9 && ok; i++) {
        int x = origin.x + (i % 3) * (rc.right - 20) / 2 + 10, y = origin.y + (i / 3) * (rc.bottom - 140) / 2 + 10;
        COLORREF c = GetPixel(screen, x, y);
        ok = c != CLR_INVALID && abs((int)GetRValue(c) - kInk[0]) <= 3 && abs((int)GetGValue(c) - kInk[1]) <= 3 &&
             abs((int)GetBValue(c) - kInk[2]) <= 3;
    }
    ReleaseDC(nullptr, screen);
    return ok;
}
}  // namespace

void tick(const Context& c) {
    if (!c.window) { g_windowSince = 0; g_up = false; return; }
    if (!g_windowSince) g_windowSince = c.now;
    g_up = c.focused && !c.pauseMenuOpen && flat(c.window);
    if (g_up) {
        if (!g_started) { g_started = true; log("gamestart: the title screen is up, the game has started"); }
    } else if (!g_started && c.now - g_windowSince >= kNoTitleMs) {
        g_started = true;
        log("gamestart: no title screen was seen, counting the game as started");
    }
}

bool started() { return g_started; }
bool titleUp() { return g_up; }
}  // namespace vp::gamestart
