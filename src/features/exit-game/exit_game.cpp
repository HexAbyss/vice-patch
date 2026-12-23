// Pause rows are created by the game's own UI. Never draw a desktop window
// as a substitute for a missing game hook.
#include "exit_game.h"
#include <atomic>
#include "features/mods-menu/mods_menu.h"
#include "shared/game.h"
#include "shared/gamelang.h"
#include "shared/inputblock.h"
#include "shared/log.h"
#include "shared/pad.h"
#include "shared/pausehook.h"
#include "shared/pausemenu.h"
#include "shared/question.h"
#include "shared/texthook.h"
#include "strings.h"

namespace vp::exit_game {
namespace {
constexpr ULONGLONG kForceMs = 10000;
ULONGLONG g_closeAt;
bool g_native, g_tried, g_dialog;
std::atomic<int> g_activate{-1};

bool acceptOnOurRow() {
    int row = pausehook::ownRow(pausemenu::selectedRow());
    if (row < 0) return false;
    g_activate = row;
    return true;
}

void nativeTexts(const strings::Text& text) {
    static const strings::Text* shown;
    if (shown == &text) return;
    bool changed = shown != nullptr;
    shown = &text;
    texthook::set(0, L"Mods");
    texthook::set(1, text.row);
    if (changed && pausemenu::alive()) pausehook::refreshLabels();
}

void nativeSetup(const Context& c) {
    if (!game::base()) return;
    g_tried = true;
    if (!pausehook::install() || !texthook::install()) {
        log("exit-game: native pause hooks unavailable; no overlay rows will be shown");
        return;
    }
    nativeTexts(strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str()));
    const pausehook::Row rows[2] = {{texthook::hash(0), 1}, {texthook::hash(1), 2}};
    g_native = pausehook::addRows(rows, 2);
    if (g_native) pausehook::onAccept(&acceptOnOurRow);
    log(g_native ? "exit-game: native pause rows enabled" : "exit-game: native pause rows unavailable; no overlay fallback");
}

bool init() {
    return question::init();
}

void tick(const Context& c) {
    gamelang::fromText(texthook::settingsText());
    if (g_closeAt && c.now > g_closeAt) {
        log("exit-game: the game did not close, ending the process");
        ExitProcess(0);
    }
    if (!g_tried) nativeSetup(c);
    if (!g_native) return;
    const strings::Text& text = strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str());
    nativeTexts(text);

    // The game owns row lifetime and rendering, including across focus changes.
    // Only input and the separate confirmation dialog depend on focus.
    if (!c.pauseMenuOpen || !c.focused) {
        g_activate = -1;
        if (g_dialog) {
            question::close();
            g_dialog = false;
        }
        return;
    }
    if (mods_menu::isOpen()) { g_activate = -1; return; }
    inputblock::install();
    int row = g_activate.exchange(-1);
    if (g_dialog) {
        question::Answer answer = question::poll(c.window, c.device);
        if (answer == question::Answer::Yes) {
            log("exit-game: confirmed, closing the game window");
            PostMessageW(c.window, WM_CLOSE, 0, 0);
            g_closeAt = c.now + kForceMs;
        } else if (answer == question::Answer::No) {
            g_dialog = false;
            question::close();
        }
    } else if (row == 0) {
        mods_menu::open();
    } else if (row == 1) {
        g_dialog = true;
        question::open({text.title, text.body, text.yes, text.no});
    }
}
}  // namespace

const Feature feature = {"exit-game", init, tick};
}  // namespace vp::exit_game
