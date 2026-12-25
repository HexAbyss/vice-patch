#include "shared/inputblock.h"
#include <windows.h>
#include <xinput.h>
#include <atomic>
#include <cstdint>
#include <vector>
#include "shared/log.h"

namespace {
// The launcher's GameInput reading (the object the game gets a pad's or the keyboard's state from) has one table of 25 entries,
// in the order of Microsoft's public header. The ones used here are:
constexpr int kKeyCount = 14, kKeyState = 15, kGamepadState = 22;
struct PadState { uint32_t buttons; float lt, rt, lx, ly, rx, ry; };

using KeyCountFn = uint32_t(__stdcall*)(void*);
using KeyStateFn = uint32_t(__stdcall*)(void*, uint32_t, void*);
using PadFn = bool(__stdcall*)(void*, PadState*);

KeyCountFn g_keyCount;
KeyStateFn g_keyState;
PadFn g_pad;
bool g_installed;
int g_tries;
ULONGLONG g_nextTry;
std::atomic<bool> g_blockOn, g_maskUpOn, g_maskDownOn;
std::atomic<int> g_holds;   // screens and questions that keep all input from the game; release() and set() leave them alone
std::atomic<ULONGLONG> g_beat;   // the loop's last tick: if it stalls, whatever it asked to hide is shown to the game again
constexpr ULONGLONG kStallMs = 250;
bool alive() { return GetTickCount64() - g_beat < kStallMs; }
std::atomic<ULONGLONG> g_keysQuietUntil;   // the keyboard stays blocked a moment after the panel closes
std::atomic<uint32_t> g_inject;            // pad buttons added to what the game reads
std::atomic<uint32_t> g_keyInject;         // a keyboard key (virtual-key code) added to what the game reads
std::atomic<uint32_t> g_held;              // pad buttons pressed while blocked, hidden until they are let go

void (*g_onRead)();
std::atomic<uint32_t> g_padCalls, g_padPressed, g_keyCalls, g_keysSeen, g_stateCalls;
std::atomic<uint32_t> g_lastButtons;
std::atomic<uint32_t> g_seenButtons;   // the pad as the game read it, before our changes (see gameRead)
std::atomic<float> g_seenLx, g_seenLy;
std::atomic<ULONGLONG> g_seenAt;

bool blockOn() { return (g_blockOn || g_holds > 0) && alive(); }
bool maskUp() { return g_maskUpOn && alive(); }
bool maskDown() { return g_maskDownOn && alive(); }
bool keysBlocked() { return blockOn() || GetTickCount64() < g_keysQuietUntil; }

uint32_t __stdcall keyCount(void* self) {
    g_keyCalls++;
    uint32_t count = g_keyCount(self);
    if (keysBlocked()) { g_keysSeen += count; return 0; }
    return count + ((g_keyInject && alive() && count < UINT32_MAX) ? 1u : 0u);
}
uint32_t __stdcall keyState(void* self, uint32_t n, void* out) {
    g_stateCalls++;
    if (keysBlocked() || !out || !n) return 0;
    uint32_t got = g_keyState(self, n, out);
    bool up = maskUp(), down = maskDown();
    uint32_t injected = alive() ? g_keyInject.load() : 0;
    struct Key { uint32_t scan, point; uint8_t vk; bool dead; };   // the launcher's KeyState, 12 bytes
    auto* keys = static_cast<Key*>(out);
    uint32_t kept = 0;
    bool alreadyDown = false;
    for (uint32_t i = 0; i < got && i < n; i++) {
        uint8_t vk = keys[i].vk;
        if ((down && (vk == VK_DOWN || vk == 'S')) || (up && (vk == VK_UP || vk == 'W'))) continue;
        if (vk == injected) alreadyDown = true;
        keys[kept++] = keys[i];
    }
    if (injected && !alreadyDown && kept < n) {
        Key key{};
        key.vk = static_cast<uint8_t>(injected);
        key.scan = MapVirtualKeyW(injected, MAPVK_VK_TO_VSC);
        keys[kept++] = key;
    }
    return kept;
}

bool __stdcall padState(void* self, PadState* out) {
    bool ok = g_pad(self, out);
    if (void (*fn)() = g_onRead) fn();
    if (!ok || !out) return ok;
    g_seenButtons = out->buttons;
    g_seenLx = out->lx;
    g_seenLy = out->ly;
    g_seenAt = GetTickCount64();
    out->buttons |= g_inject;
    uint32_t real = out->buttons;
    g_padCalls++;
    if (real) { g_padPressed++; g_lastButtons = real; }
    uint32_t held = g_held & real;   // a button let go is no longer hidden
    bool block = blockOn();
    if (block) held |= real;       // every button pressed while the panel is up stays hidden until it is let go
    g_held = held;
    if (block) *out = PadState{};
    else {
        out->buttons = real & ~held;
        if (maskDown()) {
            out->buttons &= ~0x80u;    // the launcher's DOWN bit
            if (out->ly < 0) out->ly = 0;   // sticks are up-positive
        }
        if (maskUp()) {
            out->buttons &= ~0x40u;    // UP
            if (out->ly > 0) out->ly = 0;
        }
    }
    return ok;
}

struct Range { uintptr_t from, to; };

// The reading table has a fixed shape: unused kinds all point at one function, in runs, around the three used entries.
// The used entries may be swapped by another mod, so they need only be executable
// code somewhere, not inside the host image.
bool execMem(uintptr_t a) {
    MEMORY_BASIC_INFORMATION mbi;
    return VirtualQuery(reinterpret_cast<void*>(a), &mbi, sizeof mbi) && mbi.State == MEM_COMMIT &&
           (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
}
bool looksLikeReadingTable(const uintptr_t* p, const std::vector<Range>& code) {
    auto inCode = [&](uintptr_t a) { for (const Range& r : code) if (a >= r.from && a < r.to) return true; return false; };
    uintptr_t none = p[7];
    if (!inCode(none)) return false;
    for (int i = 7; i <= 13; i++) if (p[i] != none) return false;
    for (int i = 16; i <= 21; i++) if (p[i] != none) return false;
    if (p[23] != none || p[24] != none) return false;
    for (int i : {0, 3, kKeyCount, kKeyState, kGamepadState}) if (p[i] == none || !(inCode(p[i]) || execMem(p[i]))) return false;
    return p[kKeyCount] != p[kKeyState] && p[kKeyState] != p[kGamepadState];
}

uintptr_t* findReadingTable() {
    auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    auto sec = IMAGE_FIRST_SECTION(nt);
    std::vector<Range> code, data;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        Range r{base + sec[i].VirtualAddress, base + sec[i].VirtualAddress + sec[i].Misc.VirtualSize};
        if (sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) code.push_back(r);
        else if (sec[i].Characteristics & IMAGE_SCN_MEM_READ) data.push_back(r);
    }
    static bool rangesLogged;
    if (!rangesLogged) {
        rangesLogged = true;
        vp::log("inputblock: %zu code and %zu data ranges in the host image", code.size(), data.size());
        for (const Range& r : data) vp::log("inputblock:   data %p-%p", reinterpret_cast<void*>(r.from), reinterpret_cast<void*>(r.to));
    }
    std::vector<uintptr_t*> found;
    for (const Range& r : data)
        for (uintptr_t a = (r.from + 7) & ~uintptr_t(7); a + 25 * 8 <= r.to; a += 8)
            if (looksLikeReadingTable(reinterpret_cast<const uintptr_t*>(a), code)) found.push_back(reinterpret_cast<uintptr_t*>(a));
    vp::log("inputblock: %zu candidate reading tables in the host image", found.size());
    return found.size() == 1 ? found[0] : nullptr;
}

bool swap(uintptr_t* slot, void* mine, void** original) {
    DWORD old;
    if (!VirtualProtect(slot, sizeof *slot, PAGE_READWRITE, &old)) return false;
    *original = reinterpret_cast<void*>(*slot);
    *slot = reinterpret_cast<uintptr_t>(mine);
    VirtualProtect(slot, sizeof *slot, old, &old);
    return true;
}
}  // namespace

namespace vp::inputblock {
void install(bool keepTrying) {
    if (g_installed || g_tries >= (keepTrying ? 15 : 3) || GetTickCount64() < g_nextTry) return;
    g_nextTry = GetTickCount64() + 2000;
    g_tries++;
    uintptr_t* t = findReadingTable();
    if (!t) { log("inputblock: not installed (attempt %d): the game's buttons will still reach it behind our panels", g_tries); return; }
    bool ok = swap(&t[kKeyCount], reinterpret_cast<void*>(&keyCount), reinterpret_cast<void**>(&g_keyCount)) &&
              swap(&t[kKeyState], reinterpret_cast<void*>(&keyState), reinterpret_cast<void**>(&g_keyState)) &&
              swap(&t[kGamepadState], reinterpret_cast<void*>(&padState), reinterpret_cast<void**>(&g_pad));
    g_installed = ok;
    log("inputblock: %s", ok ? "installed" : "the table could not be written");
}

void report() {
    log("inputblock: in the last second the game read the pad %u times (%u with a button down, last %08x) and the keyboard %u times (%u key reads, %u keys hidden)",
        g_padCalls.exchange(0), g_padPressed.exchange(0), g_lastButtons.load(), g_keyCalls.exchange(0), g_stateCalls.exchange(0), g_keysSeen.exchange(0));
}

bool gameRead(uint32_t& buttons, float& lx, float& ly) {
    if (GetTickCount64() - g_seenAt > 500) return false;
    buttons = g_seenButtons;
    lx = g_seenLx;
    ly = g_seenLy;
    return true;
}

void onGameRead(void (*fn)()) { g_onRead = fn; }

void press(unsigned buttons) { g_inject = buttons; }

namespace {
HHOOK g_msgHook;
// Escape also reaches the game as a window message, which the input table above does not cover: while a panel of ours has the
// input, the message is turned into a null one before the window sees it (the panel reads the key itself).
LRESULT CALLBACK dropEscape(int code, WPARAM wParam, LPARAM lParam) {
    MSG* m = reinterpret_cast<MSG*>(lParam);
    if (code >= 0 && wParam == PM_REMOVE && keysBlocked()) {
        bool esc = false;
        if (m->message == WM_KEYDOWN || m->message == WM_KEYUP || m->message == WM_SYSKEYDOWN || m->message == WM_SYSKEYUP) esc = m->wParam == VK_ESCAPE;
        else if (m->message == WM_INPUT) {   // the launcher reads the keyboard from raw input
            RAWINPUT in;
            UINT size = sizeof in;
            esc = GetRawInputData(reinterpret_cast<HRAWINPUT>(m->lParam), RID_INPUT, &in, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
                  in.header.dwType == RIM_TYPEKEYBOARD && in.data.keyboard.VKey == VK_ESCAPE;
        }
        if (esc) m->message = WM_NULL;
    }
    return CallNextHookEx(g_msgHook, code, wParam, lParam);
}
}  // namespace

namespace {
SHORT (WINAPI* g_asyncKey)(int);
SHORT WINAPI asyncKey(int vk) { return vk == VK_ESCAPE && keysBlocked() ? 0 : g_asyncKey(vk); }

DWORD (WINAPI* g_xinput)(DWORD, XINPUT_STATE*);
WORD g_xHeld;   // like g_held, for the pad as XInput gives it
// An Xbox pad is also read straight through XInput: the same hiding as padState's, so the game sees nothing of it while a panel is up.
DWORD WINAPI xinputState(DWORD index, XINPUT_STATE* out) {
    DWORD r = g_xinput(index, out);
    if (r != ERROR_SUCCESS || !out) return r;
    WORD real = out->Gamepad.wButtons;
    WORD held = g_xHeld & real;
    bool block = blockOn();
    if (block) held |= real;
    g_xHeld = held;
    if (block) {
        XINPUT_GAMEPAD zero{};
        out->Gamepad = zero;
    } else {
        out->Gamepad.wButtons = real & ~held;
        if (maskDown()) { out->Gamepad.wButtons &= ~XINPUT_GAMEPAD_DPAD_DOWN; if (out->Gamepad.sThumbLY < 0) out->Gamepad.sThumbLY = 0; }
        if (maskUp()) { out->Gamepad.wButtons &= ~XINPUT_GAMEPAD_DPAD_UP; if (out->Gamepad.sThumbLY > 0) out->Gamepad.sThumbLY = 0; }
    }
    return r;
}

// Points the host's import of `real` at `mine` (only the host's own calls: this DLL's are not touched).
bool hookImport(void* real, void* mine) {
    if (!real) return false;
    auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const IMAGE_DATA_DIRECTORY& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress) return false;
    bool done = false;
    for (auto d = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress); d->Name; d++) {
        auto thunk = reinterpret_cast<uintptr_t*>(base + d->FirstThunk);
        for (; *thunk; thunk++) {
            DWORD old;
            if (*thunk != reinterpret_cast<uintptr_t>(real) || !VirtualProtect(thunk, sizeof *thunk, PAGE_READWRITE, &old)) continue;
            *thunk = reinterpret_cast<uintptr_t>(mine);
            VirtualProtect(thunk, sizeof *thunk, old, &old);
            done = true;
        }
    }
    return done;
}

// The launcher's own SDL reading of a pad (it imports these two): the same hiding again, button by button.
bool (*g_sdlButton)(void*, int);
int16_t (*g_sdlAxis)(void*, int);
uint64_t g_sdlHeld;   // bit n: button n was pressed while a panel was up and has not been let go
bool sdlButton(void* pad, int button) {
    bool real = g_sdlButton(pad, button);
    if (button < 0 || button > 63) return real;
    uint64_t bit = 1ULL << button;
    if (blockOn()) {
        if (real) { g_sdlHeld |= bit; }
        return false;
    }
    if (!real) g_sdlHeld &= ~bit;
    return real && !(g_sdlHeld & bit);
}
int16_t sdlAxis(void* pad, int axis) { return blockOn() ? 0 : g_sdlAxis(pad, axis); }

bool hookSdl() {
    HMODULE m = GetModuleHandleW(L"SDL3.dll");
    if (!m) return false;
    g_sdlButton = reinterpret_cast<decltype(g_sdlButton)>(GetProcAddress(m, "SDL_GetGamepadButton"));
    g_sdlAxis = reinterpret_cast<decltype(g_sdlAxis)>(GetProcAddress(m, "SDL_GetGamepadAxis"));
    bool b = hookImport(reinterpret_cast<void*>(g_sdlButton), reinterpret_cast<void*>(&sdlButton));
    return hookImport(reinterpret_cast<void*>(g_sdlAxis), reinterpret_cast<void*>(&sdlAxis)) || b;
}

bool hookAsyncKey() {
    void* real = reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetAsyncKeyState"));
    g_asyncKey = reinterpret_cast<SHORT (WINAPI*)(int)>(real);
    return hookImport(real, reinterpret_cast<void*>(&asyncKey));
}

bool hookXInput() {
    HMODULE m = GetModuleHandleW(L"xinput1_4.dll");
    void* real = m ? reinterpret_cast<void*>(GetProcAddress(m, "XInputGetState")) : nullptr;
    g_xinput = reinterpret_cast<decltype(g_xinput)>(real);
    return hookImport(real, reinterpret_cast<void*>(&xinputState));
}
}  // namespace

void guardWindow(HWND window) {
    if (g_msgHook || !window) return;
    log("inputblock: Escape polling %s", hookAsyncKey() ? "guarded" : "not found in the host's imports");
    log("inputblock: SDL %s", hookSdl() ? "guarded" : "not found in the host's imports");
    log("inputblock: XInput %s", hookXInput() ? "guarded" : "not found in the host's imports");
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&dropEscape), &self);
    g_msgHook = SetWindowsHookExW(WH_GETMESSAGE, dropEscape, self, GetWindowThreadProcessId(window, nullptr));
    log("inputblock: Escape guard %s", g_msgHook ? "set" : "could not be set");
}


void maskMove(bool up, bool down) { g_maskUpOn = up; g_maskDownOn = down; }

void heartbeat() { g_beat = GetTickCount64(); }

void hold(bool on) {
    if (on) g_holds++;
    else if (g_holds > 0 && --g_holds == 0) g_keysQuietUntil = GetTickCount64() + 300;
}

void pressKey(unsigned vk) { g_keyInject = vk <= 255 ? vk : 0; }

void release() {
    g_blockOn = false;
    g_maskUpOn = g_maskDownOn = false;
    g_held = 0;
    g_keysQuietUntil = 0;
}

void set(bool on) {
    if (g_blockOn && !on) g_keysQuietUntil = GetTickCount64() + 300;
    g_blockOn = on;
}
}  // namespace vp::inputblock
