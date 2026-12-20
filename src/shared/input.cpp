#include "shared/input.h"
#include <windows.h>
#include "shared/inputblock.h"
#include "shared/lastinput.h"
#include "shared/pad.h"

namespace {
vp::Device g_device = vp::Device::KeyboardMouse;
DWORD g_lastKbm;
uint64_t g_lastPad, g_lastGame;
ULONGLONG g_padSeenAt, g_kbmAt;   // the last moment the pad was in use
bool g_started, g_sawKbm, g_noted;   // g_sawKbm: the keyboard or mouse was used for real since the start
volatile bool g_hidePointer;

// What the game reads from the pad, as one number: its buttons and the sticks in coarse steps (a stick's drift is ignored). 0 when
// it reads nothing, as on a loading screen. This is the only view of a PlayStation pad that Vodka reads straight from HID.
uint64_t gameSignature() {
    uint32_t buttons;
    float lx, ly;
    if (!vp::inputblock::gameRead(buttons, lx, ly)) return 0;
    auto step = [](float v) { return (v > 0.3f || v < -0.3f) ? static_cast<int>(v * 4) + 8 : 8; };
    return 1 + (static_cast<uint64_t>(buttons) << 8 | static_cast<uint64_t>(step(lx)) << 4 | static_cast<uint64_t>(step(ly)));
}

// A pad is plugged in, asked every couple of seconds (listing the devices is not free).
bool padPlugged() {
    static ULONGLONG at;
    static bool plugged;
    ULONGLONG now = GetTickCount64();
    if (!at || now - at > 2000) { at = now; plugged = vp::pad::connected(); }
    return plugged;
}

// The pad is being held or pushed right now, as the game reads it.
bool gameActive() {
    uint32_t buttons;
    float lx, ly;
    return vp::inputblock::gameRead(buttons, lx, ly) && (buttons || lx > 0.3f || lx < -0.3f || ly > 0.3f || ly < -0.3f);
}
}

namespace vp {
void updateInput() {
    // GetLastInputInfo moves for real keyboard and mouse input only, so the game recentring the cursor does not count.
    LASTINPUTINFO li{sizeof li, 0};
    GetLastInputInfo(&li);
    uint64_t sig = pad::signature(), game = gameSignature();
    if (!g_started) { g_started = true; g_lastKbm = li.dwTime; g_lastPad = sig; g_lastGame = game; return; }
    bool kbm = li.dwTime != g_lastKbm, padMoved = sig != g_lastPad;
    // The game's own reading counts only when the keyboard and mouse did not move at the same moment, and not when it goes quiet.
    // Vodka turns the keyboard into pad buttons, which the game reads too, so a keystroke also shows there a moment later: the
    // game's reading counts as the pad's only when no keyboard or mouse input came just before.
    ULONGLONG now = GetTickCount64();
    if (kbm) g_kbmAt = now;
    bool recentKbm = now - g_kbmAt <= 400;
    bool gameMoved = game && game != g_lastGame && !recentKbm;
    g_lastKbm = li.dwTime;
    g_lastPad = sig;
    if (game) g_lastGame = game;
    // On the map Vodka moves the cursor with the stick by sending mouse input, which GetLastInputInfo counts as a mouse's. So
    // keyboard and mouse input does not take over while the pad is in use, nor in the moment after it was let go.
    if (kbm) g_sawKbm = true;
    if (padMoved || gameMoved || (gameActive() && !recentKbm)) g_padSeenAt = now;
    // The device follows what was really used last. Vodka's own last-input byte is not a source: it does not move for the keyboard
    // and mouse once something has written it, so it is set from here instead, for the game's own prompts.
    Device was = g_device;
    if (padMoved || gameMoved) g_device = Device::Pad;
    else if (!g_sawKbm && padPlugged()) g_device = Device::Pad;   // a game that starts with a pad plugged in starts in pad mode
    else if (kbm && now - g_padSeenAt > 400) g_device = Device::KeyboardMouse;
    if (g_device != was || !g_noted) {
        g_noted = true;
        lastinput::note(g_device == Device::KeyboardMouse ? lastinput::KeyboardMouse
                        : pad::playStation() ? lastinput::PlayStationPad : lastinput::Pad);
    }
}
Device lastDevice() { return g_device; }
void hidePointer(bool on) { g_hidePointer = on; }
bool pointerHidden() { return g_hidePointer; }
}  // namespace vp
