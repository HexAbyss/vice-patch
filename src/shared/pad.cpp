#include "shared/pad.h"
#include <windows.h>
#include <xinput.h>
#include "shared/inputblock.h"
#include <cstdio>
#include <string>
#include <vector>

namespace {
struct Sdl {
    int* (*gamepads)(int*) = nullptr;            // SDL_GetGamepads: a list of ids, to SDL_free
    void* (*fromId)(int) = nullptr;              // SDL_GetGamepadFromID: a pad the launcher already opened
    bool (*button)(void*, int) = nullptr;        // SDL_GetGamepadButton
    int16_t (*axis)(void*, int) = nullptr;       // SDL_GetGamepadAxis
    void (*release)(void*) = nullptr;            // SDL_free
    int (*type)(void*) = nullptr;                // SDL_GetGamepadType (optional)
    const char* (*name)(void*) = nullptr;        // SDL_GetGamepadName (optional)
    bool ok() const { return gamepads && fromId && button && axis && release; }
};

const Sdl& sdl() {
    static Sdl s;
    if (s.ok()) return s;
    if (HMODULE m = GetModuleHandleW(L"SDL3.dll")) {   // loaded by the launcher; not loaded yet means try again later
        s.gamepads = reinterpret_cast<int* (*)(int*)>(GetProcAddress(m, "SDL_GetGamepads"));
        s.fromId = reinterpret_cast<void* (*)(int)>(GetProcAddress(m, "SDL_GetGamepadFromID"));
        s.button = reinterpret_cast<bool (*)(void*, int)>(GetProcAddress(m, "SDL_GetGamepadButton"));
        s.axis = reinterpret_cast<int16_t (*)(void*, int)>(GetProcAddress(m, "SDL_GetGamepadAxis"));
        s.release = reinterpret_cast<void (*)(void*)>(GetProcAddress(m, "SDL_free"));
        s.type = reinterpret_cast<int (*)(void*)>(GetProcAddress(m, "SDL_GetGamepadType"));
        s.name = reinterpret_cast<const char* (*)(void*)>(GetProcAddress(m, "SDL_GetGamepadName"));
    }
    return s;
}

WORD xinputMask(vp::pad::Button b) {
    switch (b) {
    case vp::pad::Button::South: return XINPUT_GAMEPAD_A;
    case vp::pad::Button::East: return XINPUT_GAMEPAD_B;
    case vp::pad::Button::West: return XINPUT_GAMEPAD_X;
    case vp::pad::Button::LeftShoulder: return XINPUT_GAMEPAD_LEFT_SHOULDER;
    case vp::pad::Button::RightShoulder: return XINPUT_GAMEPAD_RIGHT_SHOULDER;
    default: return XINPUT_GAMEPAD_RIGHT_THUMB;
    }
}

// The same buttons in the bits of GameInput, which is what the game reads (inputblock::gameRead).
uint32_t gameBit(vp::pad::Button b) {
    switch (b) {
    case vp::pad::Button::South: return 0x4;
    case vp::pad::Button::East: return 0x8;
    case vp::pad::Button::West: return 0x10;
    case vp::pad::Button::LeftShoulder: return 0x400;
    case vp::pad::Button::RightShoulder: return 0x800;
    default: return 0x2000;
    }
}

int quantize(int v) { return (v > 9000 || v < -9000) ? v / 4096 : 0; }   // a dead zone, then coarse steps
}  // namespace

namespace vp::pad {
// The launcher reads Sony's pads straight from HID (the DualShock 4 and the DualSense, wired, wireless or on Bluetooth), so that is where
// to look first. Then SDL's gamepad types 4 to 6 (PlayStation 3, 4 and 5), for a pad that a remapper shows to SDL as one.
// A pad that only XInput sees is an Xbox one.
bool sonyHid() {
    UINT n = 0;
    if (GetRawInputDeviceList(nullptr, &n, sizeof(RAWINPUTDEVICELIST)) != 0 || !n) return false;
    std::vector<RAWINPUTDEVICELIST> list(n);
    if (GetRawInputDeviceList(list.data(), &n, sizeof(RAWINPUTDEVICELIST)) == (UINT)-1) return false;
    for (UINT i = 0; i < n; i++) {
        if (list[i].dwType != RIM_TYPEHID) continue;
        RID_DEVICE_INFO info{};
        info.cbSize = sizeof info;
        UINT size = sizeof info;
        if (GetRawInputDeviceInfoW(list[i].hDevice, RIDI_DEVICEINFO, &info, &size) == (UINT)-1) continue;
        DWORD v = info.hid.dwVendorId, p = info.hid.dwProductId;
        if (v == 0x054C && (p == 0x05C4 || p == 0x09CC || p == 0x0BA0 || p == 0x0CE6 || p == 0x0DF2)) return true;
    }
    return false;
}

bool playStation() {
    if (sonyHid()) return true;
    const Sdl& s = sdl();
    if (!s.ok() || !s.type) return false;
    int n = 0;
    int* ids = s.gamepads(&n);
    bool ps = false;
    for (int i = 0; ids && i < n && !ps; i++) {
        void* gp = s.fromId(ids[i]);
        int t = gp ? s.type(gp) : 0;
        ps = t >= 4 && t <= 6;
    }
    if (ids) s.release(ids);
    return ps;
}

// What the checks above see, for the log: every pad-like HID device (usage page 1, usage 4 or 5) and Sony's, the pads SDL has
// opened and the XInput slots in use.
std::string describe() {
    std::string out;
    char buf[160];
    UINT n = 0;
    if (GetRawInputDeviceList(nullptr, &n, sizeof(RAWINPUTDEVICELIST)) == 0 && n) {
        std::vector<RAWINPUTDEVICELIST> list(n);
        if (GetRawInputDeviceList(list.data(), &n, sizeof(RAWINPUTDEVICELIST)) != (UINT)-1)
            for (UINT i = 0; i < n; i++) {
                RID_DEVICE_INFO info{};
                info.cbSize = sizeof info;
                UINT size = sizeof info;
                if (list[i].dwType != RIM_TYPEHID || GetRawInputDeviceInfoW(list[i].hDevice, RIDI_DEVICEINFO, &info, &size) == (UINT)-1) continue;
                bool padLike = info.hid.usUsagePage == 1 && (info.hid.usUsage == 4 || info.hid.usUsage == 5);
                if (!padLike && info.hid.dwVendorId != 0x054C) continue;
                snprintf(buf, sizeof buf, " hid %04lx:%04lx usage %u/%u;", info.hid.dwVendorId, info.hid.dwProductId, info.hid.usUsagePage, info.hid.usUsage);
                out += buf;
            }
    }
    const Sdl& s = sdl();
    int count = 0;
    int* ids = s.ok() ? s.gamepads(&count) : nullptr;
    for (int i = 0; ids && i < count; i++) {
        void* gp = s.fromId(ids[i]);
        snprintf(buf, sizeof buf, " sdl \"%s\" type %d;", gp && s.name ? s.name(gp) : "?", gp && s.type ? s.type(gp) : -1);
        out += buf;
    }
    if (ids) s.release(ids);
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) == ERROR_SUCCESS) { snprintf(buf, sizeof buf, " xinput %lu;", i); out += buf; }
    }
    return out.empty() ? " nothing" : out;
}

bool connected() {
    if (sonyHid()) return true;
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) == ERROR_SUCCESS) return true;
    }
    const Sdl& s = sdl();
    if (!s.ok()) return false;
    int n = 0;
    int* ids = s.gamepads(&n);
    if (ids) s.release(ids);
    return n > 0;
}

bool down(Button b) {
    uint32_t held;
    float lx, ly;
    if (inputblock::gameRead(held, lx, ly) && (held & gameBit(b))) return true;   // any pad the game reads, PlayStation pads on HID included
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) == ERROR_SUCCESS && (st.Gamepad.wButtons & xinputMask(b))) return true;
    }
    const Sdl& s = sdl();
    if (!s.ok()) return false;
    int n = 0;
    int* ids = s.gamepads(&n);
    bool pressed = false;
    for (int i = 0; ids && i < n && !pressed; i++) {
        void* gp = s.fromId(ids[i]);
        pressed = gp && s.button(gp, static_cast<int>(b));
    }
    if (ids) s.release(ids);
    return pressed;
}

int sideways() {
    int dir = 0;
    auto add = [&](bool left, bool right) { if (left) dir = -1; else if (right && !dir) dir = 1; };
    uint32_t held;
    float lx, ly;
    if (inputblock::gameRead(held, lx, ly)) add((held & 0x100) || lx < -0.5f, (held & 0x200) || lx > 0.5f);
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) != ERROR_SUCCESS) continue;
        add((st.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) || st.Gamepad.sThumbLX < -16000,
            (st.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) || st.Gamepad.sThumbLX > 16000);
    }
    const Sdl& s = sdl();
    if (!s.ok()) return dir;
    int n = 0;
    int* ids = s.gamepads(&n);
    for (int i = 0; ids && i < n; i++) {
        void* gp = s.fromId(ids[i]);
        if (!gp) continue;
        add(s.button(gp, 13) || s.axis(gp, 0) < -16000, s.button(gp, 14) || s.axis(gp, 0) > 16000);   // SDL: D-pad left 13, right 14
    }
    if (ids) s.release(ids);
    return dir;
}

int direction() {
    int dir = 0;
    auto add = [&](bool up, bool downPressed) { if (up) dir = -1; else if (downPressed && !dir) dir = 1; };
    uint32_t held;
    float lx, ly;
    if (inputblock::gameRead(held, lx, ly)) add((held & 0x40) || ly > 0.5f, (held & 0x80) || ly < -0.5f);   // sticks are up-positive
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) != ERROR_SUCCESS) continue;
        add((st.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP) || st.Gamepad.sThumbLY > 16000,
            (st.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) || st.Gamepad.sThumbLY < -16000);
    }
    const Sdl& s = sdl();
    if (!s.ok()) return dir;
    int n = 0;
    int* ids = s.gamepads(&n);
    for (int i = 0; ids && i < n; i++) {
        void* gp = s.fromId(ids[i]);
        if (!gp) continue;
        add(s.button(gp, 11) || s.axis(gp, 1) < -16000, s.button(gp, 12) || s.axis(gp, 1) > 16000);   // SDL: stick down is positive
    }
    if (ids) s.release(ids);
    return dir;
}

uint64_t signature() {
    uint64_t sig = 1469598103934665603ull;
    auto mix = [&](uint64_t v) { sig = (sig ^ v) * 1099511628211ull; };
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) != ERROR_SUCCESS) continue;
        mix(st.Gamepad.wButtons);
        mix(quantize(st.Gamepad.sThumbLX) + 100); mix(quantize(st.Gamepad.sThumbLY) + 100);
        mix(quantize(st.Gamepad.sThumbRX) + 100); mix(quantize(st.Gamepad.sThumbRY) + 100);
        mix(st.Gamepad.bLeftTrigger > 60); mix(st.Gamepad.bRightTrigger > 60);
    }
    const Sdl& s = sdl();
    if (!s.ok()) return sig;
    int n = 0;
    int* ids = s.gamepads(&n);
    for (int i = 0; ids && i < n; i++) {
        void* gp = s.fromId(ids[i]);
        if (!gp) continue;
        for (int b = 0; b <= 20; b++) mix(s.button(gp, b));
        for (int a = 0; a <= 5; a++) mix(quantize(s.axis(gp, a)) + 100);
    }
    if (ids) s.release(ids);
    return sig;
}
}  // namespace vp::pad
