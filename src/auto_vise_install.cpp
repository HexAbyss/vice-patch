#include "auto_vise_install.h"
#include "shared/log.h"
#include <filesystem>
#include <string>
#include <cwchar>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <algorithm>
#include <vector>

namespace vp {
namespace fs = std::filesystem;
namespace {
bool modulePath(HMODULE module, fs::path& path) {
    wchar_t buf[32768]{};
    DWORD n = GetModuleFileNameW(module, buf, 32768);
    if (!n || n >= 32768) return false;
    path = buf;
    return true;
}
bool fileInfo(const fs::path& path, unsigned long long& stamp, unsigned long long& size) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a) ||
        (a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return false;
    stamp = (static_cast<unsigned long long>(a.ftLastWriteTime.dwHighDateTime) << 32) | a.ftLastWriteTime.dwLowDateTime;
    size = (static_cast<unsigned long long>(a.nFileSizeHigh) << 32) | a.nFileSizeLow;
    return true;
}
// Only recognize the VicePatch plugin builds that export both identifiers.
// Do not load an unknown ASI just to inspect it.
bool ownedPlugin(const fs::path& path) {
    unsigned long long stamp, size;
    if (!fileInfo(path, stamp, size) || size < 2 || size > 64ull * 1024 * 1024) return false;
    std::ifstream f(path, std::ios::binary);
    std::vector<char> bytes(static_cast<size_t>(size));
    if (!f.read(bytes.data(), static_cast<std::streamsize>(size)) || bytes[0] != 'M' || bytes[1] != 'Z') return false;
    const char a[] = "vise_plugin_init", b[] = "VicePatchViseTick";
    return std::search(bytes.begin(), bytes.end(), a, a + sizeof(a)) != bytes.end() &&
           std::search(bytes.begin(), bytes.end(), b, b + sizeof(b)) != bytes.end();
}
bool sameFileContents(const fs::path& a, const fs::path& b) {
    unsigned long long as, az, bs, bz;
    if (!fileInfo(a, as, az) || !fileInfo(b, bs, bz) || az != bz) return false;
    std::ifstream x(a, std::ios::binary), y(b, std::ios::binary);
    if (!x || !y) return false;
    char xb[8192], yb[8192];
    while (x && y) {
        x.read(xb, sizeof xb); y.read(yb, sizeof yb);
        if (x.gcount() != y.gcount() || memcmp(xb, yb, static_cast<size_t>(x.gcount()))) return false;
    }
    return x.eof() && y.eof();
}
fs::path pendingPath(const fs::path& plugins, DWORD pid) {
    return plugins / (L"VicePatch-" + std::to_wstring(pid) + L".pending");
}
void updateReport(const fs::path& source, const char* message) {
    // This helper runs after the game exits, when the DLL's log is closed.
    // Append to the same current-run log used by the in-process logger.
    auto path = source.parent_path() / L"VicePatch.log";
    HANDLE file = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    char line[256]{};
    int length = sprintf_s(line, "[%8llu] vise-install: %s", GetTickCount64(), message);
    DWORD written = 0;
    if (length > 0) WriteFile(file, line, static_cast<DWORD>(length), &written, nullptr);
    CloseHandle(file);
}
unsigned long long processStamp(HANDLE process) {
    FILETIME created{}, exit{}, kernel{}, user{};
    if (!GetProcessTimes(process, &created, &exit, &kernel, &user)) return 0;
    return (static_cast<unsigned long long>(created.dwHighDateTime) << 32) | created.dwLowDateTime;
}
bool scheduleAfterExit(const fs::path& source, DWORD pid, unsigned long long stamp, unsigned long long size) {
    wchar_t sys[MAX_PATH]{};
    UINT n = GetSystemDirectoryW(sys, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    fs::path exe = fs::path(sys) / L"rundll32.exe";
    auto born = processStamp(GetCurrentProcess());
    if (!born) return false;
    std::wstring cmd = L"\"" + exe.wstring() + L"\" \"" + source.wstring() +
        L"\",VicePatchFinishUpdate " + std::to_wstring(pid) + L" " + std::to_wstring(born) +
        L" " + std::to_wstring(stamp) + L" " + std::to_wstring(size);
    STARTUPINFOW si{}; si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                        nullptr, nullptr, &si, &pi)) return false;
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return true;
}
}
bool isVisePlugin(HMODULE self) {
    wchar_t path[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(self, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    const wchar_t* ext = wcsrchr(path, L'.');
    return ext && !_wcsicmp(ext, L".asi");
}
bool isUpdateHelper() {
    wchar_t path[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    return !_wcsicmp(name ? name + 1 : path, L"rundll32.exe");
}

// Called by the system helper after the game exits if the ASI was locked.
// Validate the old file again so a newer user change is never overwritten.
extern "C" __declspec(dllexport) void CALLBACK VicePatchFinishUpdate(HWND, HINSTANCE, LPSTR args, int) {
    unsigned long pid = 0;
    unsigned long long born = 0, stamp = 0, size = 0;
    if (!args || sscanf_s(args, "%lu %llu %llu %llu", &pid, &born, &stamp, &size) != 4 || !pid || !born) return;
    HMODULE self{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&VicePatchFinishUpdate), &self)) return;
    fs::path source;
    if (!modulePath(self, source) || _wcsicmp(source.filename().c_str(), L"VicePatch.dll") ||
        _wcsicmp(source.parent_path().filename().c_str(), L"mods")) return;
    auto plugins = source.parent_path().parent_path() / L"plugins";
    auto pending = pendingPath(plugins, pid);
    auto dest = plugins / L"VicePatch.asi";
    HANDLE process = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return;  // Never replace while the game may still be running.
    bool sameProcess = processStamp(process) == born;
    DWORD wait = sameProcess ? WaitForSingleObject(process, INFINITE) : WAIT_FAILED;
    CloseHandle(process);
    unsigned long long nowStamp, nowSize;
    if (wait != WAIT_OBJECT_0 || !fileInfo(dest, nowStamp, nowSize) ||
        nowStamp != stamp || nowSize != size || !ownedPlugin(dest) ||
        !sameFileContents(source, pending)) return;
    if (MoveFileExW(pending.c_str(), dest.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        updateReport(source, "Updated VicePatch.asi after game exit.\n");
    else
        updateReport(source, "Could not replace VicePatch.asi after game exit.\n");
}

void ensureVisePlugin(HMODULE self) {
    fs::path source;
    if (!modulePath(self, source)) return;
    if (_wcsicmp(source.filename().c_str(), L"VicePatch.dll") ||
        _wcsicmp(source.parent_path().filename().c_str(), L"mods")) return;
    auto runtime = source.parent_path().parent_path();
    auto plugins = runtime / L"plugins";
    std::error_code ec;
    if (!fs::is_regular_file(runtime / L"vise_core.dll", ec) || !fs::is_directory(plugins, ec)) return;
    auto dest = plugins / L"VicePatch.asi";
    unsigned long long stamp = 0, size = 0;
    bool exists = fileInfo(dest, stamp, size);
    if (exists && sameFileContents(source, dest)) return;
    if (exists && !ownedPlugin(dest)) {
        log("vise-install: existing VicePatch.asi could not be identified as VicePatch; leaving it untouched");
        return;
    }
    DWORD pid = GetCurrentProcessId();
    auto temp = pendingPath(plugins, pid);
    if (!CopyFileW(source.c_str(), temp.c_str(), TRUE)) {
        log("vise-install: staging failed, Windows error %lu", GetLastError()); return;
    }
    DWORD flags = MOVEFILE_WRITE_THROUGH | (exists ? MOVEFILE_REPLACE_EXISTING : 0);
    if (MoveFileExW(temp.c_str(), dest.c_str(), flags)) {
        log("vise-install: %s plugins\\VicePatch.asi; restart to load", exists ? "updated" : "created");
        return;
    }
    DWORD error = GetLastError();
    if (exists && (error == ERROR_ACCESS_DENIED || error == ERROR_SHARING_VIOLATION ||
                   error == ERROR_USER_MAPPED_FILE) && scheduleAfterExit(source, pid, stamp, size)) {
        log("vise-install: old ASI is locked; update scheduled for game exit");
        return;
    }
    DeleteFileW(temp.c_str());
    log("vise-install: ASI update failed, Windows error %lu", error);
}
}
