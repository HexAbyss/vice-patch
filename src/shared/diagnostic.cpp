// A few lines in the log at every start, written from what Windows says about the process. Nothing personal goes in: no folders (a path
// holds the user's name), no names of programs (only counts of the modules around), and nothing leaves the machine. The mods folder is
// listed by file name, since the other mods are what a conflict is looked for among.
#include "diagnostic.h"
#include <windows.h>
#include <tlhelp32.h>
#include <cstring>
#include <set>
#include <string>
#include <vector>
#include "log.h"

namespace vp::diagnostic {
namespace {
// Kinds of module known to hook the game's graphics or input, which is where a conflict with a mod usually starts. A hint only: most of
// them work fine next to the patch. Matched against the file name in lower case; the name itself is never written to the log.
const char* const kHookers[] = {"rtss", "afterburner", "reshade", "gameoverlayrenderer", "discordhook", "graphics-hook", "nvspcap",
                                "overwolf", "medal", "bdcam", "fraps", "dxtory", "msiafterburner", "dxwrapper", "specialk", "xsplit"};

std::set<std::string> g_atStart;   // the modules seen at the start
struct ModFile { std::string name, key; int state; };   // a DLL or ASI of the mods folder; state: 0 not loaded, 1 before us, 2 after us
std::vector<ModFile> g_mods;

std::string narrow(const wchar_t* w) {
    char b[MAX_PATH * 2];
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, b, sizeof b, nullptr, nullptr);
    return n > 0 ? std::string(b) : std::string();
}

std::string lower(std::string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// The file names of the modules loaded in the process that do not live under the Windows folder.
std::vector<std::string> otherModules() {
    std::vector<std::string> out;
    wchar_t windows[MAX_PATH];
    UINT wl = GetWindowsDirectoryW(windows, MAX_PATH);
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE) return out;
    MODULEENTRY32W m = {sizeof m};
    for (BOOL ok = Module32FirstW(snap, &m); ok; ok = Module32NextW(snap, &m))
        if (!wl || _wcsnicmp(m.szExePath, windows, wl) != 0) out.push_back(narrow(m.szModule));
    CloseHandle(snap);
    return out;
}

// Where each module of the process stands in the order the loader took them: the position of `self`, and of every module by file name.
int positions(std::vector<std::string>& names) {
    int self = -1;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE) return self;
    HMODULE me = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&positions), &me);
    MODULEENTRY32W m = {sizeof m};
    for (BOOL ok = Module32FirstW(snap, &m); ok; ok = Module32NextW(snap, &m)) {
        if (m.hModule == me) self = (int)names.size();
        names.push_back(lower(narrow(m.szModule)));
    }
    CloseHandle(snap);
    return self;
}

const char* stateWords(int s) { return s == 3 ? "this one" : s == 1 ? "loaded before Vice Patch" : s == 2 ? "loaded after Vice Patch" : "not loaded"; }

// Where each mod file of the mods folder stands now. `report` writes the ones that changed since the last look (all of them when `all`).
void lookAtMods(bool all) {
    std::vector<std::string> names;
    int self = positions(names);
    for (ModFile& f : g_mods) {
        int state = 0;
        for (int i = 0; i < (int)names.size(); i++)
            if (names[i] == f.key) { state = i == self ? 3 : self >= 0 && i < self ? 1 : 2; break; }
        if (all || state != f.state) log("diagnostic: mod %s: %s", f.name.c_str(), stateWords(state));
        f.state = state;
    }
}

// Only counts are written, never the names of the programs behind the modules.
void listModules(const char* what, bool onlyNew) {
    int total = 0, hooking = 0;
    for (const std::string& name : otherModules()) {
        if (onlyNew && g_atStart.count(name)) continue;
        total++;
        std::string l = lower(name);
        for (const char* h : kHookers) if (l.find(h) != std::string::npos) { hooking++; break; }
    }
    log("diagnostic: %s: %d modules, %d of a kind known to hook games (overlays, capture tools, graphics injectors)", what, total, hooking);
    if (hooking) log("diagnostic:   such a tool may conflict with a mod; if the game does not start, try without it");
}
}  // namespace

void startup() {
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    OSVERSIONINFOW os = {sizeof os};
    if (auto fn = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"))) fn(&os);
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    const wchar_t* name = wcsrchr(exe, L'\\');
    SYSTEM_INFO si;
    GetNativeSystemInfo(&si);
    log("diagnostic: Windows %lu.%lu build %lu, %lu logical processors, process %s", os.dwMajorVersion, os.dwMinorVersion, os.dwBuildNumber,
        si.dwNumberOfProcessors, narrow(name ? name + 1 : exe).c_str());

    // The other mods: every file in the mods folder, by name and size.
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((logDirectory() + L"*").c_str(), &fd);
    int files = 0, dlls = 0;
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            std::string n = narrow(fd.cFileName), l = lower(n);
            if (l.size() > 4 && l.compare(l.size() - 4, 4, ".log") == 0) continue;
            if (l.size() > 4 && (l.compare(l.size() - 4, 4, ".dll") == 0 || l.compare(l.size() - 4, 4, ".asi") == 0)) { dlls++; g_mods.push_back({n, l, -1}); }
            if (files++ < 40) log("diagnostic: mods folder: %s (%llu bytes)", n.c_str(), ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    log("diagnostic: the mods folder holds %d files, %d of them DLLs or ASIs", files, dlls);

    for (const std::string& n : otherModules()) g_atStart.insert(n);
    listModules("outside Windows", false);
    lookAtMods(true);
}

void gameFound() {
    listModules("loaded since the start", true);
    lookAtMods(false);
}

void stillWaiting() {
    log("diagnostic: the game image was not found after the wait; the process holds:");
    listModules("outside Windows", false);
    lookAtMods(true);
}
}  // namespace vp::diagnostic
