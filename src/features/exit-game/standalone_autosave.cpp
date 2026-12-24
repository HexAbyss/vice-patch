// Experimental Windows x64 adapter for the Scarlett 1.0.2.1 image.
// No launcher, script runner, or save-file writes are required.
#include "standalone_autosave.h"
#include "shared/game.h"
#include "shared/hook.h"
#include "shared/log.h"
#include "compat/vise/vise.h"
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <initializer_list>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>

namespace vp::exit_game::autosave {
namespace {
namespace fs = std::filesystem;
constexpr uintptr_t kInterpreter = 0x03DE2550;
constexpr uintptr_t kRequestHandler = 0x04460FB0; // MISC::_REQUEST_AUTO_SAVE
constexpr uintptr_t kProgressHandler = 0x044600C0;
constexpr uintptr_t kPendingHandler = 0x0445F840; // MISC::_IS_AUTO_SAVE_PENDING
constexpr uint8_t kPrologue[] = {
    0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x55,0x53,
    0x48,0x81,0xEC,0xD8,0x04,0x00,0x00
};
// The shared hook takes at most 16 bytes, cut at an instruction boundary: the twelve bytes of pushes, which need no fixing up when replayed.
constexpr size_t kStolen = 12;
static_assert(kStolen <= sizeof kPrologue);
enum class Phase { Idle, Pending, Calling, Submitted, Fault };
std::atomic<Phase> phase{Phase::Idle};
std::atomic<ULONGLONG> deadline{0};
// Measured: the game committed SARC0015 about 56 s after the request returned,
// so 30 s timed out on saves that did complete.
constexpr ULONGLONG kSaveWaitMs = 120000;
std::atomic<uint64_t> nativeResult{0};
std::atomic<bool> bridgeSeen{false}, bridgeMode{false}, cancelQueued{false}, scriptMode{false};
std::atomic<int> bridgeError{0};
std::atomic<bool> requireCycle{false}, sawBusy{false}, cycleComplete{false};
std::atomic<ULONGLONG> lastIdleAt{0};
// Game-side save state seen after the request (tick counts, 0 = never seen).
// Logged once per request so the time the game itself needs is on record.
struct Seen { std::atomic<ULONGLONG> first{0}, last{0}; };
Seen seenBusy, seenPending, seenQueued;
std::atomic<ULONGLONG> sentAt{0};
using Interpreter = void (*)(void*);
Interpreter original = nullptr;
using Handler = void (*)(void*);
struct NativeContext {
    uint64_t* args;
    uint64_t* result;
    int32_t count;
    int32_t reserved;
};
static_assert(sizeof(NativeContext) == 24, "native ABI");
uintptr_t handlerAddress = 0;
bool installed = false, attempted = false;
thread_local bool inside = false;

// Keep SEH in a function without C++ objects requiring destruction.
bool invoke(uintptr_t address, uint64_t& value) {
    alignas(32) uint64_t args[32] = {};
    alignas(32) uint64_t result[16] = {};
    NativeContext ctx{args, result, 0, 0};
    __try { reinterpret_cast<Handler>(address)(&ctx); value = result[0]; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool titleThread(void* thread) {
    uint8_t state = 0;
    uintptr_t frame = 0, slot = 0;
    uint32_t id = 0xffffffff;
    if (!thread || !game::copy(&state, reinterpret_cast<uintptr_t>(thread) + 0x10, 1) || state != 1 ||
        !game::copy(&frame, reinterpret_cast<uintptr_t>(thread) + 0x48, sizeof frame) || !frame)
        return false;
    auto tls = static_cast<uintptr_t>(__readgsqword(0x58));
    if (!tls || !game::copy(&slot, tls, sizeof slot) || !slot ||
        !game::copy(&id, slot + 0x1454, sizeof id) || id == 0xffffffff)
        return false;
    return true;
}
void interpreterTick(void* thread) {
    if (!inside && titleThread(thread)) {
        auto p = phase.load();
        if (!cancelQueued.load() && p == Phase::Pending) {
            // Match the save manager: do not submit while a save is pending or running.
            uint64_t busy = 0, pending = 0;
            inside = true;
            bool ready = invoke(game::base() + kProgressHandler, busy) &&
                         invoke(game::base() + kPendingHandler, pending);
            inside = false;
            if (!ready || busy || pending) { original(thread); return; }
            Phase expected = Phase::Pending;
            if (GetTickCount64() < deadline.load() &&
                phase.compare_exchange_strong(expected, Phase::Calling)) {
                inside = true;
                uint64_t value = 0;
                bool ok = invoke(handlerAddress, value);
                nativeResult.store(value);
                inside = false;
                if (ok && !value) bridgeError.store(2);
                phase.store(ok && value ? Phase::Submitted : Phase::Fault);
            }
        } else if (p == Phase::Submitted && requireCycle.load()) {
            inside = true;
            uint64_t busy = 0;
            bool ok = invoke(game::base() + kProgressHandler, busy);
            inside = false;
            if (ok && busy) { sawBusy.store(true); lastIdleAt.store(0); }
            else if (ok) {
                lastIdleAt.store(GetTickCount64());
                if (sawBusy.load()) cycleComplete.store(true);
            } else lastIdleAt.store(0);
        }
    }
    original(thread);
}
bool supported(uintptr_t base) {
    IMAGE_DOS_HEADER dos{};
    IMAGE_NT_HEADERS64 nt{};
    if (!base || !game::copy(&dos, base, sizeof dos) || dos.e_magic != IMAGE_DOS_SIGNATURE ||
        dos.e_lfanew <= 0 || dos.e_lfanew > 0x1000 ||
        !game::copy(&nt, base + dos.e_lfanew, sizeof nt)) return false;
    return nt.Signature == IMAGE_NT_SIGNATURE && nt.FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64 &&
        nt.OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC &&
        nt.FileHeader.TimeDateStamp == 0x6AF783D4 && nt.OptionalHeader.SizeOfImage == 0x0B06D000;
}
bool executable(uintptr_t p) {
    MEMORY_BASIC_INFORMATION m{};
    if (!VirtualQuery(reinterpret_cast<void*>(p), &m, sizeof m) || m.State != MEM_COMMIT ||
        (m.Protect & (PAGE_GUARD | PAGE_NOACCESS))) return false;
    return (m.Protect & 0xff) == PAGE_EXECUTE_READ || (m.Protect & 0xff) == PAGE_EXECUTE_READWRITE ||
           (m.Protect & 0xff) == PAGE_EXECUTE_WRITECOPY || (m.Protect & 0xff) == PAGE_EXECUTE;
}
bool setup() {
    scriptMode.store(false);
    if (installed) return true;
    // Prefer the native bridge when its tick is actually available. This is
    // the route that produced a manifest change in the earlier successful run.
    if (bridgeSeen.load()) {
        if (!supported(game::base())) { log("standalone-save: unsupported game fingerprint"); return false; }
        bridgeMode.store(true);
        log("standalone-save: using the VISE native bridge");
        return true;
    }
    // Luau remains available as a fallback when the bridge has not loaded.
    // VISE owns the interpreter hook; never install a competing detour.
    if (GetModuleHandleW(L"vise-luau.asi")) {
        scriptMode.store(true);
        bridgeMode.store(false);
        log("standalone-save: using the VISE Luau fallback (bridge not ready)");
        return true;
    }
    if (GetModuleHandleW(L"vise_core.dll")) {
        log("standalone-save: VISE loaded; restart after auto-install of plugins\\VicePatch.asi, or check vise-install log");
        return false;
    }
    if (attempted) return false;
    attempted = true;
    auto base = game::base();
    if (!supported(base)) { log("standalone-save: unsupported game fingerprint"); return false; }
    uintptr_t target = base + kInterpreter;
    handlerAddress = base + kRequestHandler;
    uint8_t bytes[sizeof kPrologue]{};
    if (!executable(target) || !executable(handlerAddress) || !executable(base + kProgressHandler) || !executable(base + kPendingHandler) ||
        !game::copy(bytes, target, sizeof bytes) ||
        memcmp(bytes, kPrologue, sizeof bytes) != 0) {
        log("standalone-save: interpreter or native unavailable; another hook may be present");
        return false;
    }
    // Publish the trampoline before installing the hook; the detour can run immediately.
    // hook::install writes its output before patching the target.
    if (!hook::install(target, kPrologue, kStolen,
                       reinterpret_cast<void*>(&interpreterTick), reinterpret_cast<void**>(&original))) {
        log("standalone-save: interpreter hook could not be installed");
        return false;
    }
    installed = true;
    log("standalone-save: script-thread hook installed");
    return true;
}

// Use the save manager autosave native on a Luau tick.
// The script is owned by this mod and is published only after the baseline scan.
struct ScriptRequest {
    fs::path file, status;
    std::string token;
    static constexpr const char* marker = "-- VicePatch exit-save script";
    bool owned() const {
        std::ifstream f(file, std::ios::binary);
        std::string line;
        return bool(std::getline(f, line)) && line == marker;
    }
    bool publish() {
        HMODULE module = GetModuleHandleW(L"vise-luau.asi");
        wchar_t path[32768]{};
        DWORD n = module ? GetModuleFileNameW(module, path, 32768) : 0;
        if (!n || n >= 32768) return false;
        fs::path root = fs::path(path).parent_path();
        if (!_wcsicmp(root.filename().c_str(), L"plugins") ||
            !_wcsicmp(root.filename().c_str(), L"mods")) root = root.parent_path();
        wchar_t configured[32768]{};
        auto ini = logDirectory() + L"VicePatch-Autosave-Test.ini";
        GetPrivateProfileStringW(L"Test", L"scripts_dir", L"", configured, 32768, ini.c_str());
        if (!configured[0]) {
            auto viseIni = (root / L"vise.ini").wstring();
            GetPrivateProfileStringW(L"luau", L"scripts_dir", L"scripts", configured, 32768, viseIni.c_str());
        }
        fs::path dir(configured);
        if (dir.is_relative()) dir = root / dir;
        std::error_code ec;
        if (!dir.is_absolute() || !fs::is_directory(dir, ec)) return false;
        file = dir / L"vicepatch_exit_save.luau";
        status = dir / L".data" / L"vicepatch_exit_save.json";
        if (fs::exists(file, ec) && !owned()) {
            log("standalone-save: refusing to replace an unrelated script");
            file.clear(); return false;
        }
        FILETIME ft; GetSystemTimeAsFileTime(&ft);
        ULARGE_INTEGER stamp; stamp.LowPart = ft.dwLowDateTime; stamp.HighPart = ft.dwHighDateTime;
        token = std::to_string(stamp.QuadPart) + "_" + std::to_string(GetCurrentProcessId());
        std::string body = std::string(marker) + "\nlocal token = '" + token + "'\n" + R"LU(
local sent = false
local finished = false
local function report(s)
    vise.storage.set("status", token .. ":" .. s)
    vise.log("VicePatch exit-save: " .. s)
end
vise.on_tick(function(dt)
    if finished then return end
    if not vise.native.available() then
        finished = true; report("native_unavailable"); return
    end
    local okBusy, busy = pcall(vise.native.call, "MISC::_IS_SAVE_IN_PROGRESS", "->b")
    local okPending, pending = pcall(vise.native.call, "MISC::_IS_AUTO_SAVE_PENDING", "->b")
    if not okBusy or not okPending then
        finished = true; report("native_error"); return
    end
    if busy or pending then return end
    if sent then
        finished = true; report("requested_idle"); return
    end
    local stored = pcall(vise.storage.set, "token", token)
    if not stored or vise.storage.get("token") ~= token then
        finished = true; report("storage_error"); return
    end
    local ok, result = pcall(vise.native.call, "MISC::_REQUEST_AUTO_SAVE", "->b")
    vise.log("VicePatch exit-save native return: " .. tostring(result))
    if not ok then finished = true; report("native_error"); return end
    if not result then finished = true; report("rejected"); return end
    sent = true
    report("requested")
end)
)LU";
        auto tmp = file.wstring() + L"." + std::wstring(token.begin(), token.end()) + L".tmp";
        HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE) return false;
        DWORD written = 0;
        bool ok = WriteFile(h, body.data(), static_cast<DWORD>(body.size()), &written, nullptr) && written == body.size();
        CloseHandle(h);
        if (!ok || !MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            DeleteFileW(tmp.c_str()); return false;
        }
        return true;
    }
    std::string read() const {
        std::ifstream f(status, std::ios::binary | std::ios::ate);
        if (!f) return {};
        auto n = f.tellg();
        if (n <= 0 || n > 65536) return {};
        std::string data(static_cast<size_t>(n), '\0');
        f.seekg(0);
        return f.read(data.data(), static_cast<std::streamsize>(data.size())) ? data : std::string{};
    }
    ~ScriptRequest() {
        if (file.empty() || token.empty() || !owned()) return;
        std::ifstream f(file, std::ios::binary);
        std::string contents((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        f.close();
        if (contents.find("local token = '" + token + "'") != std::string::npos)
            DeleteFileW(file.c_str());
    }
};

using Snapshot = std::map<std::wstring, std::pair<long long, uintmax_t>>;
std::wstring localAppData() {
    wchar_t buf[32768]{};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", buf, 32768);
    return n && n < 32768 ? std::wstring(buf, n) : std::wstring();
}
std::vector<fs::path> saveRoots;
void discoverRoots() {
    saveRoots.clear();
    auto add = [](const fs::path& p) {
        std::error_code ec;
        if (!p.is_absolute() || !fs::is_directory(p, ec)) return;
        for (const auto& existing : saveRoots) if (existing == p) return;
        saveRoots.push_back(p);
    };
    wchar_t custom[32768]{};
    auto ini = logDirectory() + L"VicePatch-Autosave-Test.ini";
    GetPrivateProfileStringW(L"Autosave", L"save_root", L"", custom, 32768, ini.c_str());
    if (custom[0]) add(fs::path(custom));
    // Discover profile directories without requiring a particular launcher.
    auto scanData = [&](const fs::path& root) {
        if (!root.is_absolute()) return;
        add(root / L"saves");
        std::error_code ec;
        fs::directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end;
        for (size_t n = 0; !ec && it != end && n < 256; ++n, it.increment(ec)) {
            std::error_code e;
            if (it->is_directory(e)) add(it->path() / L"saves");
        }
    };
    wchar_t overrideRoot[32768]{};
    DWORD overrideSize = GetEnvironmentVariableW(L"LARP_DATA_DIR", overrideRoot, 32768);
    if (overrideSize && overrideSize < 32768) {
        std::error_code ec;
        fs::path root(overrideRoot);
        if (!root.is_absolute()) root = fs::absolute(root, ec);
        if (!ec) scanData(root);
    }
    auto scanAppData = [&](const fs::path& root) {
        if (root.empty() || !root.is_absolute()) return;
        std::error_code ec;
        fs::directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end;
        for (size_t n = 0; !ec && it != end && n < 1024; ++n, it.increment(ec)) {
            std::error_code e;
            if (!it->is_directory(e) || it->is_symlink(e)) continue;
            auto parent = it->path();
            add(parent / L"saves");
            add(parent / L"shared-saves" / L"saves");
            scanData(parent / L"data");
        }
    };
    auto local = localAppData();
    if (!local.empty()) scanAppData(fs::path(local));
    wchar_t roaming[32768]{};
    DWORD size = GetEnvironmentVariableW(L"APPDATA", roaming, 32768);
    if (size && size < 32768) scanAppData(fs::path(roaming));
    // Some standalone runners keep their data beside the executable.
    wchar_t exe[32768]{};
    size = GetModuleFileNameW(nullptr, exe, 32768);
    if (size && size < 32768) {
        auto dir = fs::path(exe).parent_path();
        scanData(dir / L"data");
        add(dir / L"shared-saves" / L"saves");
    }
    log("standalone-save: discovered %zu save roots without requiring launcher configuration", saveRoots.size());
}
// Roots are found once (at startup on a worker, or on the first request) and reused; a request that finds none looks again.
std::mutex rootsMutex;
bool rootsReady = false;
void ensureRoots() {
    std::lock_guard<std::mutex> lock(rootsMutex);
    if (rootsReady && !saveRoots.empty()) return;
    discoverRoots();
    rootsReady = true;
}
Snapshot snapshot() {
    Snapshot out;
    for (const auto& root : saveRoots) {
        std::error_code ec;
        fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end;
        for (size_t n = 0; !ec && it != end && n < 30000; ++n, it.increment(ec)) {
            if (it->is_directory(ec)) {
                auto name = it->path().filename().wstring();
                auto parent = it->path().parent_path().filename().wstring();
                // Save layout is title / profile / SARC0015 / version.
                // Skip other save containers and their payloads on each scan.
                if (it->is_symlink(ec) || (it.depth() >= 2 &&
                    name.rfind(L"SARC0015~", 0) != 0 && parent.rfind(L"SARC0015~", 0) != 0)) {
                    it.disable_recursion_pending();
                }
                continue;
            }
            if (it->path().filename() != L"manifest" || !it->is_regular_file(ec)) continue;
            auto container = it->path().parent_path().parent_path().filename().wstring();
            if (container.rfind(L"SARC0015~", 0) != 0) continue;
            auto time = fs::last_write_time(it->path(), ec);
            if (ec) break;
            auto size = fs::file_size(it->path(), ec);
            if (ec) break;
            if (size) out[it->path().wstring()] = {static_cast<long long>(time.time_since_epoch().count()), size};
        }
    }
    return out;
}
// Filesystem discovery and manifest scans run only on the worker. In
// particular, never traverse save trees from the menu/input loop.
// Checks one committed save container at the same path that was detected:
// the manifest parses, the blob count matches, every data file exists, is
// non-empty and unchanged after a short wait, and the manifest was written
// last (the game writes it as the commit record).
bool readFile(const fs::path& p, std::string& out, size_t limit) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return out.size() <= limit;
}
uint32_t le32(const std::string& b, size_t at) {
    uint32_t v = 0;
    std::memcpy(&v, b.data() + at, 4);
    return v;
}
bool verifyContainer(const fs::path& manifest, std::string& why, std::string& summary) {
    std::error_code ec;
    std::string m, blobs;
    if (!readFile(manifest, m, 4096) || m.size() < 12) { why = "manifest unreadable"; return false; }
    size_t at = 0, strings = 0;
    while (at + 4 <= m.size()) {
        const auto n = le32(m, at);
        if (n > 256 || at + 4 + n > m.size()) { why = "manifest layout invalid"; return false; }
        at += 4 + n;
        ++strings;
    }
    if (at != m.size() || strings < 3) { why = "manifest layout invalid"; return false; }
    const auto dir = manifest.parent_path();
    if (!readFile(dir / L"blobs", blobs, 64) || blobs.size() != 4) { why = "blob count missing"; return false; }
    const auto count = le32(blobs, 0);
    if (!count || count > 16) { why = "blob count invalid"; return false; }
    const auto manifestTime = fs::last_write_time(manifest, ec);
    if (ec) { why = "manifest time unreadable"; return false; }
    std::vector<uintmax_t> first(count);
    uintmax_t total = 0;
    for (uint32_t i = 0; i < count; ++i) {
        const auto f = dir / std::to_wstring(i);
        first[i] = fs::file_size(f, ec);
        if (ec || !first[i]) { why = "data file " + std::to_string(i) + " missing or empty"; return false; }
        if (fs::last_write_time(f, ec) > manifestTime) { why = "manifest is not the last file written"; return false; }
        total += first[i];
    }
    Sleep(150);
    for (uint32_t i = 0; i < count; ++i)
        if (fs::file_size(dir / std::to_wstring(i), ec) != first[i] || ec) { why = "data file still changing"; return false; }
    if (fs::last_write_time(manifest, ec) != manifestTime || ec) { why = "manifest still changing"; return false; }
    // The header file names the save; an autosave says so. Logged, not required.
    std::string header;
    bool autosave = false;
    if (readFile(dir / std::to_wstring(count - 1), header, 65536)) {
        static const char tag[] = "A\0u\0t\0o\0s\0a\0v\0e\0";
        autosave = header.find(std::string(tag, sizeof tag - 1)) != std::string::npos;
    }
    summary = std::to_string(count) + " files, " + std::to_string(total) + " bytes, header " +
              (autosave ? "marked Autosave" : "not marked Autosave");
    return true;
}
void logTiming() {
    const auto sent = sentAt.load();
    auto one = [&](const char* name, const Seen& s) {
        if (!s.first.load()) log("standalone-save: game state %s: never seen", name);
        else log("standalone-save: game state %s: seen %lld to %lld ms after request", name,
                 static_cast<long long>(s.first.load()) - static_cast<long long>(sent),
                 static_cast<long long>(s.last.load()) - static_cast<long long>(sent));
    };
    one("save-in-progress", seenBusy);
    one("autosave-pending", seenPending);
    one("autosave-queued", seenQueued);
}

std::atomic<bool> prewarmStarted{false}, manifestSeen{false};
// Startup check, log only: finds the save roots and confirms the newest autosave on disk reads as a committed container.
DWORD WINAPI prewarmWorker(LPVOID) {
    ensureRoots();
    auto snap = snapshot();
    const std::wstring* newest = nullptr;
    long long newestTime = 0;
    for (const auto& item : snap)
        if (!newest || item.second.first > newestTime) { newest = &item.first; newestTime = item.second.first; }
    if (!newest) { log("standalone-save: startup check: no autosave found in %zu roots", saveRoots.size()); return 0; }
    std::string why, summary;
    if (verifyContainer(fs::path(*newest), why, summary))
        log("standalone-save: startup check: newest autosave verified %ls: %s", newest->c_str(), summary.c_str());
    else
        log("standalone-save: startup check: newest autosave not verified (%s): %ls", why.c_str(), newest->c_str());
    return 0;
}

std::atomic<bool> active{false}, normalWriting{false};
std::atomic<Outcome> completed{Outcome::None};
void finish(Outcome outcome) {
    normalWriting.store(false);
    manifestSeen.store(false);
    phase.store(Phase::Idle);
    completed.store(outcome);
    active.store(false);
}
DWORD WINAPI saveWorker(LPVOID) {
    if (!setup()) { finish(Outcome::Failed); return 0; }
    ensureRoots();
    log("standalone-save: found %zu candidate save directories", saveRoots.size());
    auto before = snapshot();
    ScriptRequest script;
    const bool useScript = scriptMode.load();
    if (before.empty()) log("standalone-save: no existing SARC0015 manifests found in %zu roots", saveRoots.size());
    if (cancelQueued.load()) { finish(Outcome::Failed); return 0; }
    Snapshot candidate;
    ULONGLONG stableSince = 0;
    bool submittedLogged = false;
    bool scriptIdle = false;
    std::string lastWhy;
    bridgeError.store(0);
    auto started = GetTickCount64();
    deadline.store(started + 15000);
    if (useScript) {
        if (!script.publish()) {
            log("standalone-save: could not publish VISE script; game stays open");
            finish(Outcome::Failed); return 0;
        }
        phase.store(Phase::Pending);
        log("standalone-save: VISE script published; waiting for its tick");
    } else {
        phase.store(Phase::Pending);
        log("standalone-save: queued; waiting for a manifest change");
    }
    for (;;) {
        auto now = GetTickCount64();
        auto p = phase.load();
        if (useScript) {
            auto status = script.read();
            scriptIdle = status.find(script.token + ":requested_idle") != std::string::npos;
            if (p == Phase::Pending && status.find(script.token + ":requested") != std::string::npos) {
                phase.store(Phase::Submitted);
                p = Phase::Submitted;
                log("standalone-save: VISE script request accepted");
            } else if (p == Phase::Pending && (status.find(script.token + ":native_error") != std::string::npos ||
                       status.find(script.token + ":native_unavailable") != std::string::npos ||
                       status.find(script.token + ":storage_error") != std::string::npos ||
                       status.find(script.token + ":rejected") != std::string::npos)) {
                log("standalone-save: VISE script failed: %s", status.c_str());
                finish(Outcome::Failed); return 0;
            }
        }
        if (cancelQueued.load()) {
            Phase expected = Phase::Pending;
            if (phase.compare_exchange_strong(expected, Phase::Idle) || expected == Phase::Idle) {
                log("standalone-save: queued request cancelled for exit");
                finish(Outcome::Failed); return 0;
            }
        }
        if (p == Phase::Fault) {
            log("standalone-save: native invocation failed (bridge code %d)", bridgeError.load());
            finish(Outcome::Failed); return 0;
        }
        if (!useScript && p == Phase::Pending && now >= deadline.load()) {
            Phase expected = Phase::Pending;
            if (phase.compare_exchange_strong(expected, Phase::Idle)) {
                log("standalone-save: no valid script thread before deadline");
                finish(Outcome::Failed); return 0;
            }
        }
        if (p == Phase::Submitted) {
            if (!requireCycle.load()) normalWriting.store(true);
            if (!submittedLogged) {
                if (useScript) log("standalone-save: watching SARC0015 while awaiting VISE status");
                else log("standalone-save: autosave request returned 0x%llx; watching SARC0015 manifests",
                    static_cast<unsigned long long>(nativeResult.load()));
                submittedLogged = true;
            }
            Snapshot changed;
            auto after = snapshot();
            for (const auto& item : after) {
                auto old = before.find(item.first);
                if (old == before.end() || old->second != item.second) changed.insert(item);
            }
            const auto idleAt = lastIdleAt.load();
            const auto checkedAt = GetTickCount64();
            if (changed.empty()) { candidate.clear(); stableSince = 0; }
            else if (changed != candidate) {
                manifestSeen.store(true);
                candidate = changed;
                stableSince = now;
                for (const auto& item : candidate)
                    log("standalone-save: manifest changed %ls", item.first.c_str());
            }
            else if (stableSince && now - stableSince >= 400 &&
                     (useScript ? scriptIdle :
                      (!requireCycle.load() || (idleAt >= stableSince && idleAt <= checkedAt &&
                                                 checkedAt - idleAt <= 2000)))) {
                if (!useScript && !bridgeMode.load() && requireCycle.load() && !cycleComplete.load())
                    log("standalone-save: stable manifest and recent idle observed; busy transition was not sampled");
                for (const auto& item : changed) log("standalone-save: observed manifest change %ls", item.first.c_str());
                bool allOk = true;
                for (const auto& item : changed) {
                    std::string why, summary;
                    if (verifyContainer(fs::path(item.first), why, summary)) {
                        log("standalone-save: verified %ls: %s", item.first.c_str(), summary.c_str());
                    } else {
                        allOk = false;
                        if (why != lastWhy) log("standalone-save: not verified yet (%s): %ls", why.c_str(), item.first.c_str());
                        lastWhy = why;
                    }
                }
                if (!allOk) { candidate.clear(); stableSince = 0; Sleep(200); continue; }
                log("standalone-save: save written and verified %llu ms after request", static_cast<unsigned long long>(now - started));
                logTiming();
                finish(Outcome::Observed); return 0;
            }
        }
        if (now - started >= kSaveWaitMs && phase.load() != Phase::Calling) {
            // Claim Pending before clearing it so a late tick cannot start a
            // native call after the request has expired.
            Phase expected = Phase::Pending;
            if (phase.compare_exchange_strong(expected, Phase::Idle) ||
                expected != Phase::Calling) {
                log("standalone-save: timeout (manifest_change=%d, busy_seen=%d, cycle=%d, idle_sample=%d)",
                    !candidate.empty(), sawBusy.load(), cycleComplete.load(), lastIdleAt.load() != 0);
                logTiming();
                finish(Outcome::Failed); return 0;
            }
        }
        Sleep(200); // Worker only; never sleeps on the game/menu thread.
    }
}
}
// Called only from the optional VISE plugin's registered script tick.
extern "C" __declspec(dllexport) void VISE_CALL VicePatchViseTick(const vise_host_api_v1* host) {
    if (!host || host->abi_major != 1 || host->abi_minor < 10 ||
        host->size < sizeof(vise_host_api_v1) || !host->invoke_native || !host->target_image) return;
    if (!bridgeSeen.exchange(true)) log("standalone-save: VISE native bridge ready");
    static thread_local bool inBridge = false;
    if (inBridge || !bridgeMode.load() || scriptMode.load()) return;
    auto p = phase.load();
    if (p == Phase::Submitted) {
        auto probe = [&](uint64_t hash, Seen& seen) {
            vise_native_ctx_v1 c{};
            c.size = sizeof(c);
            inBridge = true;
            const auto st = host->invoke_native(host->ctx, hash, &c);
            inBridge = false;
            if (st != VISE_OK) return -1;
            if (!c.returns[0]) return 0;
            const auto t = GetTickCount64();
            ULONGLONG zero = 0;
            seen.first.compare_exchange_strong(zero, t);
            seen.last.store(t);
            return 1;
        };
        const int busy = probe(0xF5B05E48C919637Eull, seenBusy);
        probe(0xCAF5A18E7A234107ull, seenPending);
        probe(0x0F62045B14D3B3B1ull, seenQueued);
        if (!requireCycle.load()) return;
        if (busy == 1) {
            sawBusy.store(true);
            lastIdleAt.store(0);
        } else if (busy == 0) {
            lastIdleAt.store(GetTickCount64());
            if (sawBusy.load()) cycleComplete.store(true);
        } else lastIdleAt.store(0);
        return;
    }
    if (cancelQueued.load() || p != Phase::Pending) return;
    vise_target_image_info_v1 image{};
    image.size = sizeof(image);
    const auto imageStatus = host->target_image(host->ctx, &image);
    if (imageStatus != VISE_OK || image.base_address != game::base() ||
        image.coff_timestamp != 0x6AF783D4 || image.image_size != 0x0B06D000) {
        Phase expected = Phase::Pending;
        if (phase.compare_exchange_strong(expected, Phase::Fault))
            bridgeError.store(1);
        return;
    }
    vise_native_ctx_v1 busy{}, pending{};
    busy.size = sizeof(busy);
    pending.size = sizeof(pending);
    inBridge = true;
    auto busyStatus = host->invoke_native(host->ctx, 0xF5B05E48C919637Eull, &busy);
    auto pendingStatus = host->invoke_native(host->ctx, 0xCAF5A18E7A234107ull, &pending);
    inBridge = false;
    if (busyStatus != VISE_OK || pendingStatus != VISE_OK || busy.returns[0] || pending.returns[0]) return;
    Phase expected = Phase::Pending;
    if (GetTickCount64() >= deadline.load() ||
        !phase.compare_exchange_strong(expected, Phase::Calling)) return;
    vise_native_ctx_v1 ctx{};
    ctx.size = sizeof(ctx);
    inBridge = true;
    const auto status = host->invoke_native(host->ctx, 0xC558FB942845F764ull   /* MISC::_REQUEST_SCRIPT_SAVE: written within about two seconds, where _REQUEST_AUTO_SAVE waits about 50 s of running time */, &ctx);
    inBridge = false;
    nativeResult.store(ctx.returns[0]);
    if (status != VISE_OK) bridgeError.store(100 + static_cast<int>(status));
    else if (!ctx.returns[0]) bridgeError.store(2);
    sentAt.store(GetTickCount64());
    phase.store(status == VISE_OK && ctx.returns[0] ? Phase::Submitted : Phase::Fault);
}

void prewarm() {
    if (prewarmStarted.exchange(true)) return;
    HANDLE t = CreateThread(nullptr, 0, prewarmWorker, nullptr, 0, nullptr);
    if (t) { SetThreadPriority(t, THREAD_PRIORITY_BELOW_NORMAL); CloseHandle(t); }
}
bool quitUnsafe() {
    const auto p = phase.load();
    if (p != Phase::Submitted || manifestSeen.load()) return true;   // before the request, while it is handed over, or once a write is seen
    const auto now = GetTickCount64();
    if (now - sentAt.load() < 1500) return true;   // the game's queue is seen up to about a second after the request
    if (seenQueued.last.load() >= sentAt.load() && now - seenQueued.last.load() < 600) return true;
    for (const Seen* x : {&seenBusy, &seenPending})   // the game began writing: it stays unsafe until the flow ends, so the button never comes back
        if (x->last.load() >= sentAt.load() && x->last.load()) {
            manifestSeen.store(true);
            return true;
        }
    return false;
}
bool busy() { return active.load() || completed.load() != Outcome::None; }
bool submitted() { return phase.load() == Phase::Submitted; }
bool normalSaving() { return normalWriting.load(); }
void cancelBeforeSubmit() {
    cancelQueued.store(true);
    Phase expected = Phase::Pending;
    phase.compare_exchange_strong(expected, Phase::Idle);
}
bool request(bool waitForCycle) {
    if (completed.load() != Outcome::None) return false;
    bool expected = false;
    if (!active.compare_exchange_strong(expected, true)) {
        log("standalone-save: already waiting");
        return false;
    }
    requireCycle.store(waitForCycle);
    for (Seen* x : {&seenBusy, &seenPending, &seenQueued}) { x->first.store(0); x->last.store(0); }
    sawBusy.store(false);
    cycleComplete.store(false);
    manifestSeen.store(false);
    lastIdleAt.store(0);
    cancelQueued.store(false);
    HANDLE worker = CreateThread(nullptr, 0, saveWorker, nullptr, 0, nullptr);
    if (!worker) {
        active.store(false);
        log("standalone-save: could not start worker");
        return false;
    }
    SetThreadPriority(worker, THREAD_PRIORITY_BELOW_NORMAL);
    CloseHandle(worker);
    return true;
}
Outcome poll() {
    return completed.exchange(Outcome::None);
}

} // namespace vp::exit_game::autosave
