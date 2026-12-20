#include "gamestart.h"
#include "shared/log.h"

namespace vp::gamestart {
namespace {
constexpr ULONGLONG kNoTitleMs = 60000;        // started without ever seeing it, this long after the window appeared

bool g_started, g_up;
ULONGLONG g_windowSince;

}  // namespace

void tick(const Context& c) {
    if (!c.window) { g_windowSince = 0; g_up = false; return; }
    if (!g_windowSince) g_windowSince = c.now;
    g_up = c.focused && !c.pauseMenuOpen && c.state.hudTitle;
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
