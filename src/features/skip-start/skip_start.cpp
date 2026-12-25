// Passes the title screen that waits for a click on "Player" (see README.md in this folder).
#include "skip_start.h"
#include <mmdeviceapi.h>
#include <audiopolicy.h>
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
constexpr int kTableTries = 4;                 // tries through the game's key table alone, before a real Shift is added while the game is in front
constexpr ULONGLONG kQuietFromMs = 0;          // from the first key: the screen can take it on the first or second try
constexpr ULONGLONG kQuietMaxMs = 30000;       // never held back longer than this, whatever happens
constexpr ULONGLONG kPadHoldMs = 150;          // how long the pad's A is held
constexpr unsigned kPadA = 0x4;                // A in the bits of the launcher's pad state

ULONGLONG g_upSince, g_lastTry, g_padUntil, g_keyUntil, g_mutedAt;
bool g_muted;
int g_tries;

// The "Player" prompt of that screen is the Shift key. It is added to what the game reads from its own key table (`inputblock::pressKey`),
// not sent to Windows: no other program can get it when the player has switched away, and Windows sees no Shift to count (five quick presses
// start Sticky Keys, which beeps). The table may name Shift with either code, so the tries take turns.
// If the table does not take it, a real Shift is sent to Windows, but only while the game window is the one in front, so it can reach no other program.
void pressShift() {
    INPUT in[2] = {};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wScan = in[1].ki.wScan = 0x2A;
    in[0].ki.dwFlags = KEYEVENTF_SCANCODE;
    in[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
    SendInput(1, &in[0], sizeof(INPUT));
    Sleep(80);
    SendInput(1, &in[1], sizeof(INPUT));
}

unsigned shiftFor(int attempt) { return (attempt & 1) ? VK_SHIFT : VK_LSHIFT; }

// The game plays a click when the screen takes the key. This mutes the game's own audio session (not the device, not other programs)
// while the key is being pressed, and gives it back as soon as the screen is gone.
void muteGame(bool on) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioSessionManager2* mgr = nullptr;
    IAudioSessionEnumerator* list = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&en))) &&
        SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) &&
        SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&mgr))) &&
        SUCCEEDED(mgr->GetSessionEnumerator(&list))) {
        int n = 0;
        list->GetCount(&n);
        for (int i = 0; i < n; i++) {
            IAudioSessionControl* ctl = nullptr;
            if (FAILED(list->GetSession(i, &ctl)) || !ctl) continue;
            IAudioSessionControl2* ctl2 = nullptr;
            ISimpleAudioVolume* vol = nullptr;
            DWORD pid = 0;
            if (SUCCEEDED(ctl->QueryInterface(__uuidof(IAudioSessionControl2), reinterpret_cast<void**>(&ctl2))) && SUCCEEDED(ctl2->GetProcessId(&pid)) &&
                pid == GetCurrentProcessId() && SUCCEEDED(ctl->QueryInterface(__uuidof(ISimpleAudioVolume), reinterpret_cast<void**>(&vol))))
                vol->SetMute(on ? TRUE : FALSE, nullptr);
            if (vol) vol->Release();
            if (ctl2) ctl2->Release();
            ctl->Release();
        }
    }
    if (list) list->Release();
    if (mgr) mgr->Release();
    if (dev) dev->Release();
    if (en) en->Release();
    if (SUCCEEDED(co)) CoUninitialize();
    g_muted = on;
}

bool init() { return true; }

// The pad comes first: A is added to what the game reads from the pad. Without a pad the keyboard is used.
void tick(const Context& c) {
    lastinput::watch();
    if (g_padUntil && c.now >= g_padUntil) { inputblock::press(0); g_padUntil = 0; }
    if (g_keyUntil && c.now >= g_keyUntil) { inputblock::pressKey(0); g_keyUntil = 0; }
    bool up = gamestart::titleUp();
    if (g_muted && (!up || g_tries >= kMaxTries || c.now - g_mutedAt > kQuietMaxMs || c.now - g_upSince > kQuietMaxMs + kQuietFromMs)) {
        if (!up) Sleep(400);   // the click comes a moment after the key: give it time to play into silence
        muteGame(false);
    }
    hidePointer(up);   // the pointer has no use on this screen, whatever the input
    if (!up || g_tries >= kMaxTries) { g_upSince = 0; return; }
    // No check on which window is in front: the key goes into the game's own key table (the pad's A into its own pad read), so it
    // reaches this process only, and the screen is passed even while the player is in another window.
    if (!g_upSince) { g_upSince = c.now; log("skip-start: the title screen is up"); }
    if (!g_muted && c.now - g_upSince >= kQuietFromMs) { muteGame(true); g_mutedAt = c.now; }
    if (c.now - g_lastTry < kRetryMs) return;
    g_lastTry = c.now;
    g_tries++;
    bool pad = pad::connected();
    log("skip-start: pressing %s (try %d, game window %s)", pad ? "A on the pad" : (g_tries & 1 ? "VK_SHIFT" : "VK_LSHIFT"), g_tries, c.focused ? "in front" : "behind");
    if (pad) {
        // The launcher never sees the A added here, so it would keep the prompts of the title screen: say which pad this is.
        lastinput::note(lastPadIsPlayStation() ? lastinput::PlayStationPad : lastinput::Pad);
        inputblock::install();
        inputblock::press(kPadA);
        g_padUntil = c.now + kPadHoldMs;
    }
    else {
        inputblock::install();
        inputblock::pressKey(shiftFor(g_tries));
        g_keyUntil = c.now + kPadHoldMs;
        // The game does not read its key table while its window is behind, but it reads its pad table: with no pad present the A goes
        // into that table as well, and reaches this process only.
        if (!c.focused) { inputblock::press(kPadA); g_padUntil = c.now + kPadHoldMs; }
        if (g_tries >= kTableTries && c.focused && !(GetAsyncKeyState(VK_MENU) & 0x8000) && GetForegroundWindow() == c.window) pressShift();
    }
}
}  // namespace

const Feature feature = {"skip-start", init, tick};
}  // namespace vp::skip_start
