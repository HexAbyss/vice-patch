#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "gameplay_save_indicator.h"
#include "shared/save_sprite.h"
#include <algorithm>
#include <cmath>
namespace vp::exit_game::gameplay_indicator {
namespace {
save_sprite::Sprite banner;
ULONGLONG shownSince = 0;   // the circle stays at least five seconds, though the save takes about two
}
void tick(const Context& c, bool visible) {
    if (visible && !shownSince) shownSince = c.now;
    if (!visible && shownSince && c.now - shownSince < 5000) visible = true;
    else if (!visible) shownSince = 0;
    if (!visible || c.pauseMenuOpen || !c.window || c.state.hudTitle) {
        save_sprite::hide(banner); return;
    }
    RECT r{};
    POINT origin{0, 0};
    if (!GetClientRect(c.window, &r) || !ClientToScreen(c.window, &origin) ||
        r.right < 200 || r.bottom < 150) {
        save_sprite::hide(banner); return;
    }
    // Scale to the smaller axis so ultrawide and narrow windows keep the
    // same proportions. Margins follow the same scale.
    double scale = std::min(r.right / 1920.0, r.bottom / 1080.0);
    int h = std::max(1, (int)std::lround(34 * scale));
    int w = h;
    int marginX = (int)std::lround(14 * scale);
    int marginY = (int)std::lround(14 * scale);
    banner.bright = true;
    save_sprite::show(banner, c.window, save_art::Art::Circle,
        origin.x + r.right - marginX - w, origin.y + r.bottom - marginY - h, w, h, c.now);
}
}
