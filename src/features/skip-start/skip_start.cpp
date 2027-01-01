// Passes the title screen that waits for a click on "Player" (see README.md in this folder).
#include "skip_start.h"
#include "shared/gamestart.h"
#include "shared/input.h"
#include "shared/inputblock.h"
#include "shared/lastinput.h"
#include "shared/log.h"
#include "shared/pad.h"

namespace vp::skip_start {
namespace {
constexpr ULONGLONG kRetryMs = 500;            // the game takes the key only once its opening is over (about 7 s): it is sent again after this
constexpr int kMaxTries = 120;
constexpr ULONGLONG kPadHoldMs = 150;          // how long the pad's A is held
constexpr unsigned kPadA = 0x4;                // A in the bits of the launcher's pad state

ULONGLONG g_upSince, g_lastTry, g_padUntil;
int g_tries;

// On native launchers, TrueKeys maps menu Enter to the same accept action as a click.
// The ASI can also be loaded but inactive on a launcher that is not native.
bool trueKeysNative() {
    return GetModuleHandleW(L"hustler_game.dll") && GetModuleHandleW(L"truekeys.asi");
}

bool enterBusy() {
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    return down(VK_RETURN) || down(VK_MENU) || down(VK_CONTROL) || down(VK_LWIN) || down(VK_RWIN) || down(VK_SHIFT);
}

bool pressKey(WORD scan) {
    INPUT in[2] = {};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wScan = in[1].ki.wScan = scan;
    in[0].ki.dwFlags = KEYEVENTF_SCANCODE;
    in[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
    if (!SendInput(1, &in[0], sizeof(INPUT))) return false;
    Sleep(80);
    // Always release our key, even if the foreground window changed during the hold.
    if (!SendInput(1, &in[1], sizeof(INPUT))) {
        Sleep(1);
        return SendInput(1, &in[1], sizeof(INPUT)) != 0;
    }
    return true;
}

bool init() { return true; }

// The pad comes first: A is added to what the game reads from the pad. Without a pad the keyboard is used.
void tick(const Context& c) {
    lastinput::watch();
    if (g_padUntil && c.now >= g_padUntil) { inputblock::press(0); g_padUntil = 0; }
    bool up = gamestart::titleUp();
    hidePointer(up);   // the pointer has no use on this screen, whatever the input
    if (!up || g_tries >= kMaxTries) { g_upSince = 0; return; }
    if (!g_upSince) { g_upSince = c.now; log("skip-start: the title screen is up"); }
    if (c.now - g_lastTry < kRetryMs) return;
    g_lastTry = c.now;
    bool pad = pad::connected();
    if (pad) {
        inputblock::install();
        pad = inputblock::canPress();
    }
    if (pad) {
        log("skip-start: pressing A on the pad (try %d)", ++g_tries);
        // The launcher never sees the A added here, so it would keep the prompts of the title screen: say which pad this is.
        lastinput::note(lastPadIsPlayStation() ? lastinput::PlayStationPad : lastinput::Pad);
        inputblock::press(kPadA);
        g_padUntil = c.now + kPadHoldMs;
    } else {
        const bool enter = trueKeysNative();
        if (enter && enterBusy()) return;   // never turn a held Alt into Alt+Enter
        // The pad lookup can take time. Send only to the game, never to an overlay or another app.
        if (!c.window || GetForegroundWindow() != c.window) return;
        bool sent = pressKey(enter ? 0x1C : 0x2A);
        log("skip-start: %s %s (try %d)", sent ? "pressed" : "could not send", enter ? "Enter (TrueKeys)" : "Shift", ++g_tries);
    }
}
}  // namespace

const Feature feature = {"skip-start", init, tick};
}  // namespace vp::skip_start
