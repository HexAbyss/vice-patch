#ifndef NOMINMAX
#define NOMINMAX
#endif
// The game owns the pause rows and their icons. The save notice is passive.
#include "exit_game.h"
#include "standalone_autosave.h"
#include "gameplay_save_indicator.h"
#include "shared/save_art.h"
#include <atomic>
#include <algorithm>
#include "features/mods-menu/mods_menu.h"
#include "features/game-options/game_options.h"
#include "shared/gamestart.h"
#include "shared/game.h"
#include "shared/gamelang.h"
#include "shared/inputblock.h"
#include "shared/log.h"
#include "shared/pausehook.h"
#include "shared/pausemenu.h"
#include "shared/question.h"
#include "shared/texthook.h"

namespace vp::exit_game {
namespace {
bool nativeReady = false, tried = false;
std::atomic<int> selected{-1};
bool saving = false, freshNeeded = false, failureChoice = false, requestNotice = false;
ULONGLONG noticeUntil = 0, closeAt = 0;
constexpr int firstRow = 6;

bool acceptOurRow() {
    int row = pausehook::ownRow(pausemenu::selectedRow());
    if (row < 0 || row >= 2) return false;
    selected.store(row);
    return true;
}

void setupNative() {
    if (tried || !game::base()) return;
    tried = true;
    if (!pausehook::install() || !texthook::install()) {
        log("exit-game: native pause hooks unavailable; no desktop buttons installed");
        return;
    }
    texthook::set(0, L"Mods");
    texthook::set(1, L"Save and exit");
    texthook::set(2, L"────────────────────────");
    // Both rows are copied from the game's source list. Icon 1 is the
    // game's Game icon and icon 2 is its Quit icon, including selected states.
    const pausehook::Row rows[] = {{texthook::hash(0), 1}, {texthook::hash(1), 2}};
    nativeReady = pausehook::addRows(rows, 2);
    if (nativeReady) pausehook::onAccept(&acceptOurRow);
    log("exit-game: native pause rows %s", nativeReady ? "enabled" : "unavailable");
}

void showSaveFailure() {
    if (question::isOpen()) question::close();
    noticeUntil = 0;
    failureChoice = true;
    question::open({L"Save not confirmed", L"Return to game and try again to autosave and quit.",
                    L"Quit without saving", L"Return to game"});
}

void startSave() {
    if (saving || closeAt || failureChoice) return;
    saving = true;
    noticeUntil = 0;
    closeAt = 0;
    requestNotice = true;
    question::notice(L"Requesting autosave", L"Please close the pause menu to continue.", true);
    log("exit-game: Save and exit selected; requesting autosave from pause menu");
    // Queue immediately. The adapter invokes the native only on its
    // supported script tick. Keep the pause menu open.
    freshNeeded = autosave::busy();
    if (freshNeeded) {
        autosave::cancelBeforeSubmit();
    } else if (!autosave::request(true)) {
        saving = false;
        showSaveFailure();
    }
}

void tick(const Context& c) {
    setupNative();
    if (saving && requestNotice && autosave::submitted()) {
        requestNotice = false;
        question::notice(L"Saving game", L"Autosave in progress. Please wait.", true);
    }
    auto result = autosave::poll();
    if (saving && result != autosave::Outcome::None) {
        if (!freshNeeded) {
            saving = false;
            noticeUntil = c.now + 4000;
            if (result == autosave::Outcome::Observed) {
                log("exit-game: stable manifest and idle status observed; preparing normal close");
                // Start the full exit notice duration only after the
                // save cycle and stable manifest have been observed.
                question::notice(L"Exiting game", L"Autosaving Completed", false);
                closeAt = c.now + 3000;
                noticeUntil = closeAt;
            } else {
                log("exit-game: save unconfirmed; game stays open");
                showSaveFailure();
            }
            game_options::resetTimer();
        }
    }
    if (saving && freshNeeded && !autosave::busy()) {
        freshNeeded = false;
        if (!autosave::request(true)) {
            saving = false;
            showSaveFailure();
        }
    }
    if (closeAt && c.now >= closeAt && c.focused) {
        if (c.window) {
            question::close();
            closeAt = 0;
            noticeUntil = 0;
            log("exit-game: requesting normal window close");
            PostMessageW(c.window, WM_CLOSE, 0, 0);
        } else {
            closeAt = 0;
            noticeUntil = c.now + 5000;
            question::notice(L"Exit unavailable", L"The game window could not be found.", false);
        }
    }
    if (failureChoice && question::isOpen()) {
        auto answer = question::poll(c.window, c.device);
        if (answer != question::Answer::None) {
            failureChoice = false;
            question::close();
            if (answer == question::Answer::Yes && c.focused && c.window) {
                log("exit-game: player chose quit without saving");
                PostMessageW(c.window, WM_CLOSE, 0, 0);
            } else {
                log("exit-game: returned to game after unconfirmed save");
            }
        }
    } else if (question::isOpen()) {
        if (!saving && noticeUntil && c.now >= noticeUntil) {
            question::close();
            noticeUntil = 0;
        } else {
            question::poll(c.window, c.device);
        }
    }

    if (nativeReady && !pausehook::nativeRows()) {
        nativeReady = false;
        log("exit-game: native pause rows became unavailable");
    }
    if (nativeReady && c.focused && c.pauseMenuOpen && !mods_menu::isOpen()) {
        if (row == 0 && !saving && !closeAt && !failureChoice) mods_menu::open();
        else if (row == 1) startSave();
    }
    gameplay_indicator::tick(c, autosave::normalSaving() && !saving && !closeAt);
    bool suspended = !gamestart::started() || c.state.hudTitle || saving || closeAt || failureChoice;
    bool canRequest = c.focused && !c.pauseMenuOpen && !c.state.hudShop;
    if (game_options::due(c.now, suspended, canRequest) && !autosave::busy()) {
        log("game-options: interval autosave requested");
        autosave::request();
    }
}

bool init() {
    game_options::load();
    if (!question::init()) return false;
    save_art::init();
    return true;
}
} // namespace
void prepare() { setupNative(); }
const Feature feature = {"exit-game", init, tick};
} // namespace vp::exit_game
