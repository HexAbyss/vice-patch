// Vice Patch: fixes and small additions for the game, in one DLL. Put VicePatch.dll in the launcher's mods folder.
// This file only runs the loop. What the mod does lives in src/features/, one folder each; src/shared/ is what they share.
#include <windows.h>
#include <cstring>
#include <string>
#include "features.h"
#include "features/update/config.h"
#include "features/loading-cover/cover.h"
#include "auto_vise_install.h"
#include "shared/diagnostic.h"
#include "shared/feature.h"
#include "shared/game.h"
#include "settings_layout.h"
#include "shared/gamestart.h"
#include "shared/inputblock.h"
#include "shared/log.h"
#include "shared/window.h"

namespace {
// A nightly says which one it is in the log ("build.bat nightly" defines both names).
#ifdef VP_NIGHTLY
#define VP_TEXT2(x) #x
#define VP_TEXT(x) VP_TEXT2(x)
constexpr char kBuild[] = " (nightly " VP_TEXT(VP_NIGHTLY) ", " VP_TEXT(VP_COMMIT) ")";
#else
constexpr char kBuild[] = "";
#endif

// The language the game was told to use (the launcher passes it in the environment), else the system's.
std::wstring gameLocale() {
    wchar_t buf[LOCALE_NAME_MAX_LENGTH] = L"";
    GetEnvironmentVariableW(L"LARP_GAME_LANGUAGE", buf, LOCALE_NAME_MAX_LENGTH);
    std::wstring v = buf;
    if (v.empty() || !_wcsicmp(v.c_str(), L"auto") || !_wcsicmp(v.c_str(), L"default") || !_wcsicmp(v.c_str(), L"system")) {
        GetUserDefaultLocaleName(buf, LOCALE_NAME_MAX_LENGTH);
        v = buf;
    }
    for (wchar_t& c : v) if (c == L'_') c = L'-';
    return v;
}

DWORD WINAPI installViseCompanion(LPVOID module) {
    vp::ensureVisePlugin(static_cast<HMODULE>(module));
    return 0;
}

DWORD WINAPI run(LPVOID) {
    wchar_t path[MAX_PATH];
    HMODULE self;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&run), &self);
    GetModuleFileNameW(self, path, MAX_PATH);
    std::wstring dir = path;
    dir.resize(dir.find_last_of(L'\\') + 1);
    vp::openLog(dir.c_str());
    vp::organizeSettings(dir);
    if (HANDLE installer = CreateThread(nullptr, 0, installViseCompanion, self, 0, nullptr)) CloseHandle(installer);

    std::wstring locale = gameLocale();
    vp::log("Vice Patch %s%s started, language %ls", vp::update_feature::kVersion, kBuild, locale.c_str());
    vp::diagnostic::startup();
    bool on[16] = {};
    for (int i = 0; i < vp::kFeatureCount && i < 16; i++) {
        on[i] = vp::kFeatures[i].init();
        vp::log("feature %s: %s", vp::kFeatures[i].name, on[i] ? "on" : "off");
    }

    bool attached = false;
    game::State last{};
    ULONGLONG nextAttach = 0, waitingSince = GetTickCount64();
    bool reportedWaiting = false;
    bool secondBlock = false;   // the features that are not in the first block run from here on
    for (;;) {
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }

        ULONGLONG now = GetTickCount64();
        vp::inputblock::heartbeat();   // if this loop stalls, what is hidden from the game is given back
        if (!vp::loading_cover::done()) vp::loading_cover::tick(vp::gameWindow(), now);   // the loading cover, from the moment the window is up
        if (!attached) {
            if (now < nextAttach) continue;
            nextAttach = now + 500;
            if (!(attached = game::attach())) {
                if (!reportedWaiting && now - waitingSince > 30000) { reportedWaiting = true; vp::diagnostic::stillWaiting(); }
                continue;
            }
            vp::log("game image found");
            vp::diagnostic::gameFound();
        }
        game::State s;
        memset(&s, 0, sizeof s);   // padding included, so the comparison below sees only real changes
        if (!game::read(s)) continue;
        if (memcmp(&s, &last, sizeof s)) {
            vp::log("frontend=%u userPause=%u menuPause=%u sysPause=%u extraPause=%u hudPause=%u hudShop=%u hudTitle=%u -> pause menu %s", s.frontend,
                    s.userPause, s.menuPause, s.sysPause, s.extraPause, s.hudPause, s.hudShop, s.hudTitle, game::pauseMenuOpen(s) ? "open" : "closed");
            last = s;
        }

        HWND gw = vp::gameWindow();
        HWND front = GetForegroundWindow();
        // Our own windows (a feature's overlay) are on this thread, and count as the game being in front.
        bool focused = gw && !IsIconic(gw) && front && (front == gw || GetWindowThreadProcessId(front, nullptr) == GetCurrentThreadId());
        vp::inputblock::guardWindow(gw);
        vp::updateInput();
        vp::Context c{s, game::pauseMenuOpen(s), gw, focused, vp::lastDevice(), locale, now};
        bool was = vp::gamestart::started();
        vp::gamestart::tick(c);
        // From the moment the game has started, because the game's input table can only be found then, and the page of the first block
        // and the Exit row both need input to be hidden from the game.
        if (vp::gamestart::started()) vp::inputblock::install(true);
        if (!was && vp::gamestart::started()) {
            vp::log("startup: the game has started, the first block begins");
            for (int i = 0; i < vp::kFeatureCount && i < 16; i++)
                if (on[i] && vp::kFeatures[i].first && vp::kFeatures[i].start) vp::kFeatures[i].start();
        }
        if (vp::gamestart::started() && !secondBlock) {
            bool busy = false;
            for (int i = 0; i < vp::kFeatureCount && i < 16; i++) busy = busy || (on[i] && vp::kFeatures[i].first && vp::kFeatures[i].busy && vp::kFeatures[i].busy());
            if (!busy) {
                secondBlock = true;
                vp::log("startup: the first block is done, the second begins");
                for (int i = 0; i < vp::kFeatureCount && i < 16; i++)
                    if (on[i] && !vp::kFeatures[i].first && vp::kFeatures[i].start) vp::kFeatures[i].start();
            }
        }
        for (int i = 0; i < vp::kFeatureCount && i < 16; i++) {
            ULONGLONG began = GetTickCount64();
            const vp::Feature& f = vp::kFeatures[i];
            if (on[i] && (f.first ? vp::gamestart::started() : secondBlock)) f.tick(c);
            if (ULONGLONG took = GetTickCount64() - began; took > 100) vp::log("%s: a tick took %llu ms", f.name, took);
        }
    }
}
}  // namespace

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        if (vp::isUpdateHelper()) return TRUE;
        if (vp::isVisePlugin(inst)) return TRUE;   // the ASI forwards VISE ticks to the DLL in mods; no second worker
        DisableThreadLibraryCalls(inst);
        CloseHandle(CreateThread(nullptr, 0, run, nullptr, 0, nullptr));  // not in the loader lock: the windows and the poll run there
    }
    return TRUE;
}
