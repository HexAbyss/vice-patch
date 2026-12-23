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
}
void tick(const Context& c, bool visible) {
    if (!visible || !c.focused || c.pauseMenuOpen || !c.window || c.state.hudTitle) {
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
    int h = std::max(1, (int)std::lround(72 * scale));
    int w = std::max(1, (int)std::lround(h * 478.0 / 128.0));
    int marginX = (int)std::lround(36 * scale);
    int marginY = (int)std::lround(36 * scale);
    save_sprite::show(banner, c.window, save_art::Art::Autosaving,
        origin.x + r.right - marginX - w, origin.y + r.bottom - marginY - h, w, h, c.now);
}
}
