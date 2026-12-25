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
#include "shared/save_sprite.h"
#include <cmath>

namespace vp::exit_game {
namespace {
bool nativeReady = false, tried = false;
std::atomic<int> selected{-1};
// The Save and exit flow. `saving` is true from the click until the result is handled.
bool saving = false, freshNeeded = false, failureChoice = false;
bool waitingForUnpause = false;   // the pause menu is still up and is being closed for the player
bool needRequest = false;         // the save has not been requested (yet, or any more)
bool paused = false;              // the player opened the pause menu again mid-flow: popups hidden, the exit held back
bool inflightOnPause = false;     // the game was already writing when the flow paused; that write is never interrupted
bool cancelledOnPause = false;    // a queued request was cancelled for the pause; its result is dropped
bool haveHeld = false;            // the save finished (or failed) while paused; shown when the player continues
autosave::Outcome held = autosave::Outcome::None;
bool autoCloseFailed = false;     // the menu did not close: the player is asked to close it
ULONGLONG closeAt = 0;
ULONGLONG closeNext = 0, pulseEnd = 0;
ULONGLONG stripAt = 0, exitAt = 0;   // when the Autosaving strip first showed; when it hands over to the Exiting strip
// The save itself takes about two seconds; the strips stay long enough to be read.
constexpr ULONGLONG kSavingStripMs = 3000, kExitStripMs = 2000, kFallbackButtonMs = 8000;
int closeTries = 0;
int shownStage = 0;               // 0 none, 1 Autosaving, 2 Exiting game; times 2, plus 1 for the "close the menu" wording
bool confirmQuit = false;          // "Are you sure you want to quit without saving?" is up
bool rowShownBusy = false;
float circleFade = 0;   // 0..1: the row circle fades in and out with the pause menu
ULONGLONG fadeTick = 0;
ULONGLONG pauseShownAt = 0;   // when the pause menu last opened
save_sprite::Sprite rowCircle;

// The row is "working" from the click until the result is handled, paused or not; it ignores clicks meanwhile.
bool rowBusy() { return (saving || closeAt) && !failureChoice; }

bool acceptOurRow() {
    int row = pausehook::ownRow(pausemenu::selectedRow());
    if (row < 0) return false;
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
    // Both rows are copied from the game's source list. Icon 1 is the
    // game's Game icon and icon 2 is its Quit icon, including selected states.
    const pausehook::Row rows[] = {{texthook::hash(0), 1}, {texthook::hash(1), 2}};
    nativeReady = pausehook::addRows(rows, 2);
    if (nativeReady) pausehook::onAccept(&acceptOurRow);
    log("exit-game: native pause rows %s", nativeReady ? "enabled" : "unavailable");
}

void showSaveFailure() {
    confirmQuit = false;
    if (question::isOpen()) question::close();
    shownStage = 0;
    failureChoice = true;
    question::open({L"Save not confirmed", L"", L"Quit without saving", L"Return to game"});
}

void beginClosing(ULONGLONG now) {
    waitingForUnpause = true;
    autoCloseFailed = false;
    closeTries = 0;
    closeNext = now + 250;
    pulseEnd = 0;
}

// A real key press (scan code), as if the player pressed it: the game reads Escape from the window's keyboard events, which the
// game's input table the mod can add to does not cover.
void sendEscape(bool down) {
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wScan = 0x01;   // Escape
    in.ki.dwFlags = KEYEVENTF_SCANCODE | (down ? 0 : KEYEVENTF_KEYUP);
    SendInput(1, &in, sizeof(in));
}

// Presses Escape for the player, whatever device was used last. Three tries, then the player is asked.
void autoClose(const Context& c) {
    if (pulseEnd) {
        if (c.now >= pulseEnd) {
            inputblock::pressKey(0);
            sendEscape(false);
            pulseEnd = 0;
            closeNext = c.now + 1200;
        }
        return;
    }
    if (c.now < closeNext) return;
    if (closeTries >= 3) {
        if (!autoCloseFailed) {
            autoCloseFailed = true;
            log("exit-game: the pause menu did not close; asking the player to close it");
        }
        return;
    }
    ++closeTries;
    // Escape on every device, a pad included: it is the one button that closes the menu whichever way the player plays.
    log("exit-game: closing the pause menu (try %d, Escape)", closeTries);
    inputblock::pressKey(VK_ESCAPE);
    sendEscape(true);
    pulseEnd = c.now + 70;   // a quick tap, like a hand
}

void startSave(const Context& c) {
    if (closeAt || failureChoice || saving) return;   // already working: the row is greyed, a click does nothing
    saving = true;
    needRequest = true;
    paused = haveHeld = cancelledOnPause = inflightOnPause = false;
    stripAt = exitAt = 0;
    held = autosave::Outcome::None;
    log("exit-game: Save and exit selected; closing the pause menu");
    beginClosing(c.now);
}

void requestSaveAfterUnpause() {
    waitingForUnpause = false;
    needRequest = false;
    log("exit-game: pause menu closed; requesting autosave");
    freshNeeded = autosave::busy();
    if (freshNeeded) {
        autosave::cancelBeforeSubmit();
    } else if (!autosave::request(true)) {
        saving = false;
        showSaveFailure();
    }
}

// The save's result: the exit notice and the close, or the failure panel.
void handleResult(const Context& c, autosave::Outcome result) {
    saving = false;
    haveHeld = false;
    held = autosave::Outcome::None;
    if (result == autosave::Outcome::Observed) {
        log("exit-game: stable manifest and idle status observed; preparing normal close");
        exitAt = std::max<ULONGLONG>(c.now, (stripAt ? stripAt : c.now) + kSavingStripMs);   // the Autosaving strip stays up at least three seconds
        closeAt = exitAt + kExitStripMs;
    } else {
        log("exit-game: save unconfirmed; game stays open");
        showSaveFailure();
    }
    game_options::resetTimer();
}

// One strip for the current stage. It exists (fully transparent) from the click, while the pause menu is being closed, so no window
// appears or disappears for the game at that moment; it fades in once the menu is gone. The row of the pause menu shows the work meanwhile.
void syncNotice(const Context& c) {
    if (failureChoice || confirmQuit) return;
    int stage = 0;
    bool hold = false;
    if (saving && waitingForUnpause && !paused) {
        stage = 1;
        hold = !autoCloseFailed;   // when the menu would not close, the strip asks the player to close it and is shown at once
    } else if (!c.pauseMenuOpen) {
        if (closeAt && c.now >= exitAt) stage = 2;
        else if ((saving || closeAt) && !paused && !waitingForUnpause) stage = 1;
    }
    int want = stage * 2 + (stage == 1 && autoCloseFailed ? 1 : 0);
    if (want != shownStage) {
        if (shownStage && question::isOpen()) question::close();
        shownStage = want;
        if (stage == 1) question::notice(L"Autosaving", autoCloseFailed ? L"Close the pause menu to save and quit." : L"", true, autoCloseFailed);
        else if (stage == 2) question::notice(L"Exiting game", L"Autosaving completed.", false);
    }
    if (shownStage) question::hold(hold);
    if (stage == 1 && !hold && !stripAt) stripAt = c.now;
    // Only as a fallback, if the save is taking far longer than it should: "Quit now without saving", never while the game queues or writes.
    question::setExtra(shownStage == 2 && stripAt && c.now - stripAt >= kFallbackButtonMs && !autosave::quitUnsafe() ? L"Quit now without saving" : nullptr);
}

void openQuitConfirm() {
    log("exit-game: quit without saving asked for; asking to confirm");
    confirmQuit = true;
    if (question::isOpen()) question::close();
    shownStage = 0;
    question::open({L"Are you sure you want to quit without saving?", L"", L"Quit without saving", L"Keep saving"});
}

// "Saving..." on the row while the work is going on, with the loading circle at the bottom left of the window.
void syncRow(const Context& c) {
    const bool busy = rowBusy();
    if (nativeReady && busy != rowShownBusy) {
        rowShownBusy = busy;
        texthook::set(1, busy ? L"Saving\u2026" : L"Save and exit");
        if (c.pauseMenuOpen && pausemenu::alive()) pausehook::refreshLabels();
    }
    // The circle fades in with the pause menu's own fade (a quarter second) and out again when it closes.
    const double dt = fadeTick && c.now > fadeTick ? double(c.now - fadeTick) : 0;
    fadeTick = c.now;
    if (!c.pauseMenuOpen) pauseShownAt = 0;
    else if (!pauseShownAt) pauseShownAt = c.now;
    // The game blurs the scene first and its rows come in about half a second later: the circle follows the row, not the blur.
    const bool visible = busy && c.pauseMenuOpen && c.now - pauseShownAt >= 550;
    circleFade = static_cast<float>(std::clamp<double>(circleFade + (visible ? dt / 300.0 : -dt / 90.0), 0.0, 1.0));   // out with the rows
    const double eased = circleFade * circleFade * (3 - 2 * circleFade);
    RECT r{};
    POINT origin{0, 0};
    if (circleFade > 0 && c.window && GetClientRect(c.window, &r) && ClientToScreen(c.window, &origin) &&
        r.right >= 200 && r.bottom >= 150) {
        const double sx = r.right / 1920.0, sy = r.bottom / 1080.0;
        int size = std::max(1, (int)std::lround(38 * sy));
        // Just after the row's text in the game's 1080p layout (measured from a screenshot at 1920x1080).
        save_sprite::show(rowCircle, c.window, save_art::Art::Circle,
            origin.x + (int)std::lround(204 * sx) - size / 2, origin.y + (int)std::lround(754 * sy) - size / 2, size, size, c.now,
            (int)std::lround(255 * eased));
    } else {
        save_sprite::hide(rowCircle);
    }
}

void tick(const Context& c) {
    setupNative();
    static bool warmed = false;
    if (!warmed && gamestart::started()) {
        warmed = true;
        question::warm(c.window);
        if (c.window) {   // the row's circle: its window and picture are made now, at no opacity
            save_sprite::show(rowCircle, c.window, save_art::Art::Circle, 0, 0, 38, 38, c.now, 0);
            save_sprite::hide(rowCircle);
        }
        autosave::prewarm();
    }

    // The player opened the pause menu again while the flow was running: hold the mod's own steps, never the game's write.
    if (saving && !paused && !waitingForUnpause && !failureChoice && c.pauseMenuOpen) {
        paused = true;
        inflightOnPause = autosave::submitted();
        if (!inflightOnPause) {
            autosave::cancelBeforeSubmit();
            cancelledOnPause = true;
        }
        log("exit-game: pause menu opened; flow paused (%s)", inflightOnPause ? "the game's write continues" : "request held back");
    }

    if (saving && waitingForUnpause && c.focused) {
        if (c.pauseMenuOpen) {
            autoClose(c);
        } else {
            inputblock::pressKey(0);
            if (pulseEnd) sendEscape(false);
            pulseEnd = 0;
            waitingForUnpause = false;
            autoCloseFailed = false;
            if (needRequest) requestSaveAfterUnpause();
        }
    }

    // The pause menu was closed again: the flow continues by itself, where it was.
    if (saving && paused && !c.pauseMenuOpen && c.focused) {
        paused = false;
        if (!autosave::busy()) cancelledOnPause = false;
        log("exit-game: pause menu closed; continuing (%s)",
            haveHeld ? "the save already finished" : inflightOnPause ? "the game is still writing" : "requesting the save now");
        if (haveHeld) handleResult(c, held);
        else if (!inflightOnPause) requestSaveAfterUnpause();
    }

    auto result = autosave::poll();
    if (result != autosave::Outcome::None) {
        if (cancelledOnPause && result == autosave::Outcome::Failed && !inflightOnPause) {
            cancelledOnPause = false;   // the request we held back; nothing was written
        } else if (saving && paused) {
            held = result;
            haveHeld = true;
            log("exit-game: save finished while paused; shown when the player continues");
        } else if (saving && !waitingForUnpause && !failureChoice) {
            if (!freshNeeded) handleResult(c, result);
        }
    }
    if (saving && freshNeeded && !autosave::busy()) {
        freshNeeded = false;
        if (!autosave::request(true)) {
            saving = false;
            showSaveFailure();
        }
    }

    if (closeAt && c.now >= closeAt && c.focused && !c.pauseMenuOpen) {
        if (c.window) {
            question::close();
            shownStage = 0;
            closeAt = 0;
            log("exit-game: requesting normal window close");
            PostMessageW(c.window, WM_CLOSE, 0, 0);
        } else {
            closeAt = 0;
            question::notice(L"Exit unavailable", L"The game window could not be found.", false);
        }
    }

    // The confirmation closes by itself if the save moves on while it is up (writing, finished, or the pause menu opened).
    if (confirmQuit && (!saving || c.pauseMenuOpen || autosave::quitUnsafe())) {
        log("exit-game: quit confirmation closed (%s)", !saving ? "the save finished" : c.pauseMenuOpen ? "the pause menu opened" : "the game is writing");
        confirmQuit = false;
        question::close();
        shownStage = 0;
    }
    syncNotice(c);
    if (confirmQuit && question::isOpen()) {
        auto answer = question::poll(c.window, c.device);
        if (answer == question::Answer::Yes && c.focused && c.window) {
            log("exit-game: player confirmed quit without saving");
            confirmQuit = false;
            question::close();
            PostMessageW(c.window, WM_CLOSE, 0, 0);
        } else if (answer != question::Answer::None) {
            log("exit-game: player kept saving");
            confirmQuit = false;
            question::close();
            shownStage = 0;
        }
    } else if (failureChoice && question::isOpen()) {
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
    } else if (question::isBusy()) {
        auto answer = question::poll(c.window, c.device);
        if (answer == question::Answer::Extra && shownStage == 2 && !autosave::quitUnsafe()) openQuitConfirm();
    }

    // Only the game renders the two menu rows. No desktop copies or
    // fallback windows are created when the native hook is unavailable.
    int row = selected.exchange(-1);
    if (nativeReady && !pausehook::nativeRows()) {
        nativeReady = false;
        log("exit-game: native pause rows became unavailable");
    }
    if (nativeReady && c.focused && c.pauseMenuOpen && !mods_menu::isOpen()) {
        if (row == 0 && !saving && !closeAt && !failureChoice) mods_menu::open();
        else if (row == 1) startSave(c);
    }
    syncRow(c);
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
