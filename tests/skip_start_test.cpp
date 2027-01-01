// Passing the title screen (src/features/skip-start). The pad, the game's input and the launcher's byte are stand-ins, and SendInput too,
// so no key is ever sent to the machine running the test.
#include <windows.h>
#include <vector>
static HWND g_window = reinterpret_cast<HWND>(1);
static bool g_native, g_trueKeys, g_loseFocus;
static bool g_failDown, g_failUp;
static int g_held;
static int g_sent;
static std::vector<KEYBDINPUT> g_events;
static UINT WINAPI fakeSend(UINT n, INPUT* in, int) {
    bool up = (in->ki.dwFlags & KEYEVENTF_KEYUP) != 0;
    if (!up && g_failDown) return 0;
    if (up && g_failUp) { g_failUp = false; return 0; }
    g_events.push_back(in->ki);
    g_sent++;
    if (g_loseFocus) g_window = nullptr;
    return n;
}
static HMODULE WINAPI fakeModule(LPCWSTR name) {
    bool loaded = name && ((!wcscmp(name, L"hustler_game.dll") && g_native)
                        || (!wcscmp(name, L"truekeys.asi") && g_trueKeys));
    return loaded ? reinterpret_cast<HMODULE>(1) : nullptr;
}
static HWND WINAPI fakeForeground() { return g_window; }
static SHORT WINAPI fakeKey(int vk) { return vk == g_held ? -32768 : 0; }
#define GetModuleHandleW fakeModule
#define GetForegroundWindow fakeForeground
#define GetAsyncKeyState fakeKey
#define SendInput fakeSend
#include "../src/features/skip-start/skip_start.cpp"
#include "check.h"

static void checkPair(int first, int vk) {
    CHECK(g_sent == first + 2);
    if (g_sent != first + 2) return;
    UINT scan = MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    CHECK(scan && g_events[first].wScan == scan && g_events[first + 1].wScan == scan);
    CHECK(g_events[first].dwFlags == KEYEVENTF_SCANCODE);
    CHECK(g_events[first + 1].dwFlags == (KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP));
}

static bool g_up, g_pad, g_hidden, g_canPress = true;
static std::vector<unsigned> g_pressed;
namespace vp {
namespace gamestart { bool titleUp() { return g_up; } }
namespace pad { bool connected() { return g_pad; } }
namespace inputblock { void install(bool) {} void press(unsigned b) { g_pressed.push_back(b); } bool canPress() { return g_canPress; } }
namespace lastinput { void watch() {} void note(Kind) {} }
void hidePointer(bool on) { g_hidden = on; }
bool lastPadIsPlayStation() { return false; }
}

int main() {
    const std::wstring locale = L"en-US";
    vp::Context c{{}, false, g_window, true, vp::Device::KeyboardMouse, locale, 10000};
    auto tick = [&](ULONGLONG now) { c.now = now; vp::skip_start::feature.tick(c); };

    tick(10000);
    CHECK(!g_hidden && !g_sent && g_pressed.empty());   // no title screen: nothing happens

    g_up = true;
    tick(11000);
    CHECK(g_hidden && g_sent == 2);                     // Shift, down and up
    checkPair(0, VK_LSHIFT);
    g_trueKeys = true;                                 // the ASI can be present but dormant when not native
    tick(11499);
    CHECK(g_sent == 2);                                 // not before the game had time to take it
    tick(11500);
    CHECK(g_sent == 4);
    checkPair(2, VK_LSHIFT);

    g_native = true;
    g_pad = true;
    tick(12000);
    CHECK(g_sent == 4 && g_pressed == std::vector<unsigned>{0x4});   // with a pad, its A
    tick(12149);
    CHECK(g_pressed.size() == 1);
    tick(12150);
    CHECK(g_pressed.back() == 0);                       // let go

    g_trueKeys = false;
    g_canPress = false;                                 // a pad, but no way to add its A to what the game reads: Shift
    tick(12650);
    CHECK(g_sent == 6 && g_pressed.size() == 2);
    checkPair(4, VK_LSHIFT);
    g_trueKeys = true;
    tick(13150);                                       // native with TrueKeys and no reading table
    checkPair(6, VK_RETURN);
    g_pad = false;
    tick(13649);
    CHECK(g_sent == 8);
    tick(13650);                                       // native with TrueKeys, keyboard only
    checkPair(8, VK_RETURN);
    g_window = reinterpret_cast<HWND>(2);              // focus changed after the title check
    tick(14150);
    CHECK(g_sent == 10);
    g_window = c.window;
    ULONGLONG now = 14150;
    for (int held : {VK_MENU, VK_CONTROL, VK_LWIN, VK_RWIN, VK_SHIFT, VK_RETURN}) {
        g_held = held;
        tick(now += 500);
        CHECK(g_sent == 10);
    }
    g_held = 0;
    g_loseFocus = true;
    tick(now += 500);
    checkPair(10, VK_RETURN);                          // release even when focus changes during the press
    g_loseFocus = false;
    g_window = c.window;
    g_up = false;
    tick(now += 500);
    CHECK(!g_hidden && g_sent == 12);                  // stop as soon as the selector closes

    // Native without TrueKeys still uses Shift on the keyboard and A on a usable pad.
    g_trueKeys = false;
    g_up = true;
    tick(now += 500);
    checkPair(12, VK_LSHIFT);
    g_pad = true;
    g_canPress = true;
    tick(now += 500);
    CHECK(g_sent == 14 && g_pressed.size() == 3 && g_pressed.back() == 0x4);
    tick(now += 150);
    CHECK(g_pressed.size() == 4 && g_pressed.back() == 0);

    for (int i = 0; i < 300; i++) tick(now += 500);
    size_t presses = 0;
    for (unsigned b : g_pressed) presses += b != 0;
    CHECK(presses + g_sent / 2 == 120);                 // it gives up in the end

    g_up = false;
    tick(1000000);
    CHECK(!g_hidden);

    int before = g_sent;
    g_failDown = true;
    CHECK(!vp::skip_start::pressKey(0x1C) && g_sent == before); // don't release a key we couldn't press
    g_failDown = false;
    g_failUp = true;
    CHECK(vp::skip_start::pressKey(0x1C));                       // retry an unsuccessful release
    checkPair(before, VK_RETURN);
    return report("skip_start_test");
}
