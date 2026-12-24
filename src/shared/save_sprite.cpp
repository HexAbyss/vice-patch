#include <algorithm>
#include "shared/save_sprite.h"
#include "shared/layered.h"
using namespace Gdiplus;
namespace vp::save_sprite {
namespace {
LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(h, m, w, l);
}
bool create(Sprite& s) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"VicePatchSaveSprite";
    RegisterClassW(&wc);
    s.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE |
        WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT, wc.lpszClassName, L"Vice Patch",
        WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    return s.hwnd != nullptr;
}
}
void hide(Sprite& s) {
    if (s.shown) ShowWindow(s.hwnd, SW_HIDE);
    s.shown = false;
    s.frame = -1;
}
void show(Sprite& s, HWND game, save_art::Art art, int x, int y, int w, int h, ULONGLONG now, int alpha) {
    if (!game || IsIconic(game) || w < 1 || h < 1) {
        hide(s); return;
    }
    if (!s.hwnd && !create(s)) return;
    layered::own(s.hwnd, game);
    int frame = int((now / 25) % 48);
    bool moved = !s.shown || s.x != x || s.y != y || s.w != w || s.h != h;
    if (!moved && s.frame == frame && s.alpha == alpha) return;
    Bitmap bmp(w, h, PixelFormat32bppPARGB);
    bool drawn;
    {
        Graphics g(&bmp);
        g.Clear(Color(0, 0, 0, 0));
        drawn = save_art::draw(g, art, 0, 0, float(w), float(h), now, s.bright);
    }
    if (!drawn) { hide(s); return; }
    if (moved) SetWindowPos(s.hwnd, nullptr, x, y, w, h, SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW);
    layered::Win win;
    win.hwnd = s.hwnd; win.w = w; win.h = h;
    layered::blit(win, bmp, (BYTE)std::clamp(alpha, 0, 255));
    s.alpha = alpha;
    s.x = x; s.y = y; s.w = w; s.h = h; s.frame = frame; s.shown = true;
}
}
