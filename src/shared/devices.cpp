#include "shared/devices.h"
#include <windows.h>
#include <windows.gaming.input.h>
#include <xinput.h>
#include <atomic>
#include <cmath>
#include <vector>
#include "shared/log.h"

namespace vp::devices {
namespace {
using namespace ABI::Windows::Gaming::Input;
using Pads = ABI::Windows::Foundation::Collections::IVectorView<RawGameController*>;

std::atomic<ULONGLONG> g_kbmAt;          // the keyboard or mouse, hooked
ULONGLONG g_padAt[3];                    // [1] Xbox, [2] PlayStation: the last time each moved
Kind g_plugged = Kind::None;
bool g_xinputOn;

LRESULT CALLBACK keyboardHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && !(reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam)->flags & LLKHF_INJECTED)) g_kbmAt = GetTickCount64();
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

LRESULT CALLBACK mouseHook(int code, WPARAM wParam, LPARAM lParam) {
    static POINT at;
    if (code == HC_ACTION) {
        auto* m = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
        if (!(m->flags & LLMHF_INJECTED) && (wParam != WM_MOUSEMOVE || m->pt.x != at.x || m->pt.y != at.y)) g_kbmAt = GetTickCount64();
        at = m->pt;
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// The hooks run on the thread that set them, so that thread only waits for messages.
DWORD WINAPI hookThread(LPVOID) {
    HHOOK k = SetWindowsHookExW(WH_KEYBOARD_LL, keyboardHook, GetModuleHandleW(nullptr), 0);
    HHOOK m = SetWindowsHookExW(WH_MOUSE_LL, mouseHook, GetModuleHandleW(nullptr), 0);
    vp::log("devices: keyboard hook %s, mouse hook %s", k ? "set" : "failed", m ? "set" : "failed");
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {}
    return 0;
}

// Windows.Gaming.Input, loaded by hand so the DLL needs no import library for it.
struct Wgi {
    HRESULT (WINAPI* init)(int) = nullptr;
    HRESULT (WINAPI* factory)(HSTRING, REFIID, void**) = nullptr;
    HRESULT (WINAPI* ref)(PCWSTR, UINT32, HSTRING_HEADER*, HSTRING*) = nullptr;
    IRawGameControllerStatics* statics = nullptr;
    bool tried = false;
};
Wgi g_wgi;

struct Seen { void* pad; std::vector<boolean> buttons; std::vector<GameControllerSwitchPosition> switches; std::vector<double> axes; };
std::vector<Seen> g_seen;
ULONGLONG g_listAt;

bool openWgi() {
    if (g_wgi.tried) return g_wgi.statics != nullptr;
    g_wgi.tried = true;
    HMODULE combase = LoadLibraryW(L"combase.dll");
    if (!combase) return false;
    g_wgi.init = reinterpret_cast<decltype(g_wgi.init)>(GetProcAddress(combase, "RoInitialize"));
    g_wgi.factory = reinterpret_cast<decltype(g_wgi.factory)>(GetProcAddress(combase, "RoGetActivationFactory"));
    g_wgi.ref = reinterpret_cast<decltype(g_wgi.ref)>(GetProcAddress(combase, "WindowsCreateStringReference"));
    if (!g_wgi.init || !g_wgi.factory || !g_wgi.ref) return false;
    g_wgi.init(1);   // multithreaded; fine if this thread already has an apartment
    static const wchar_t name[] = L"Windows.Gaming.Input.RawGameController";
    HSTRING_HEADER header;
    HSTRING cls;
    if (FAILED(g_wgi.ref(name, static_cast<UINT32>(wcslen(name)), &header, &cls))) return false;
    HRESULT hr = g_wgi.factory(cls, __uuidof(IRawGameControllerStatics), reinterpret_cast<void**>(&g_wgi.statics));
    log("devices: Windows.Gaming.Input %s (0x%lx)", SUCCEEDED(hr) ? "ready" : "not available", static_cast<unsigned long>(hr));
    return SUCCEEDED(hr);
}

// Whether this pad's reading differs from the one before it: a button or switch changed, or an axis moved clearly (drift is under it).
bool moved(Seen& s, IRawGameController* pad) {
    UINT32 nb = 0, ns = 0, na = 0;
    pad->get_ButtonCount(reinterpret_cast<INT32*>(&nb));
    pad->get_SwitchCount(reinterpret_cast<INT32*>(&ns));
    pad->get_AxisCount(reinterpret_cast<INT32*>(&na));
    std::vector<boolean> b(nb);
    std::vector<GameControllerSwitchPosition> sw(ns);
    std::vector<double> ax(na);
    UINT64 stamp;
    if (FAILED(pad->GetCurrentReading(nb, b.data(), ns, sw.data(), na, ax.data(), &stamp))) return false;
    bool first = s.buttons.empty() && s.switches.empty() && s.axes.empty();
    bool diff = false;
    if (!first) {
        diff = b != s.buttons || sw != s.switches;
        for (UINT32 i = 0; i < na && i < s.axes.size() && !diff; i++) diff = std::fabs(ax[i] - s.axes[i]) > 0.15;
    }
    if (first || diff) { s.buttons = b; s.switches = sw; s.axes = ax; }   // the axes' base moves only when one did, so slow drift never adds up
    return diff;
}

Kind kindOf(IRawGameController* pad) {
    UINT16 vendor = 0;
    pad->get_HardwareVendorId(&vendor);
    return vendor == 0x054c ? Kind::PlayStation : Kind::Xbox;   // Sony's pads have shapes; any other pad is marked with letters
}

void pollWgi(ULONGLONG now) {
    if (!openWgi()) return;
    static std::vector<IRawGameController*> pads;
    if (!g_listAt || now - g_listAt > 2000) {
        g_listAt = now;
        for (auto* p : pads) p->Release();
        pads.clear();
        Pads* list = nullptr;
        if (SUCCEEDED(g_wgi.statics->get_RawGameControllers(&list)) && list) {
            unsigned n = 0;
            list->get_Size(&n);
            for (unsigned i = 0; i < n; i++) {
                IRawGameController* p = nullptr;
                if (SUCCEEDED(list->GetAt(i, &p)) && p) pads.push_back(p);
            }
            list->Release();
        }
        Kind found = Kind::None;
        static size_t said = ~size_t(0);
        for (auto* p : pads) { Kind k = kindOf(p); if (found != Kind::PlayStation) found = k; }
        if (said != pads.size()) {   // the pads Windows lists, once per change: a Steam virtual pad shows as Valve's, and counts as Xbox
            said = pads.size();
            for (auto* p : pads) {
                UINT16 v = 0, id = 0;
                p->get_HardwareVendorId(&v);
                p->get_HardwareProductId(&id);
                log("devices: pad %04x:%04x counts as %s", v, id, kindOf(p) == Kind::PlayStation ? "PlayStation" : "Xbox");
            }
        }
        if (found != g_plugged) {
            g_plugged = found;
            log("devices: pad plugged in: %s", found == Kind::PlayStation ? "PlayStation" : found == Kind::Xbox ? "Xbox" : "none");
        }
        g_seen.clear();
    }
    if (g_seen.size() != pads.size()) { g_seen.assign(pads.size(), Seen{}); }
    for (size_t i = 0; i < pads.size(); i++)
        if (moved(g_seen[i], pads[i])) g_padAt[kindOf(pads[i]) == Kind::PlayStation ? 2 : 1] = now;
}

void pollXInput(ULONGLONG now) {
    static DWORD last[4];
    g_xinputOn = false;
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE st;
        if (XInputGetState(i, &st) != ERROR_SUCCESS) { last[i] = 0; continue; }
        // XInput is Xbox's own: the packet number moves with any change, drift included, so only buttons and clear stick moves count
        DWORD sig = st.Gamepad.wButtons | (st.Gamepad.bLeftTrigger > 40) << 16 | (st.Gamepad.bRightTrigger > 40) << 17 |
                    (st.Gamepad.sThumbLX / 12000 + 3) << 20 | (st.Gamepad.sThumbLY / 12000 + 3) << 23 |
                    (st.Gamepad.sThumbRX / 12000 + 3) << 26 | (st.Gamepad.sThumbRY / 12000 + 3) << 29;
        sig |= 1u << 19;   // never 0, so 0 means the first look
        if (last[i] && sig != last[i]) g_padAt[1] = now;
        last[i] = sig;
        g_xinputOn = true;
    }
}
}  // namespace

void start() {
    static bool done;
    if (done) return;
    done = true;
    CloseHandle(CreateThread(nullptr, 0, hookThread, nullptr, 0, nullptr));
}

void poll() {
    ULONGLONG now = GetTickCount64();
    pollXInput(now);
    pollWgi(now);
}

Kind last() {
    ULONGLONG kbm = g_kbmAt, xbox = g_padAt[1], ps = g_padAt[2];
    ULONGLONG newest = kbm > xbox ? kbm : xbox;
    if (ps > newest) newest = ps;
    if (!newest) return Kind::None;
    return newest == ps ? Kind::PlayStation : newest == xbox ? Kind::Xbox : Kind::KeyboardMouse;
}

Kind plugged() { return g_plugged != Kind::None ? g_plugged : g_xinputOn ? Kind::Xbox : Kind::None; }
}  // namespace vp::devices
