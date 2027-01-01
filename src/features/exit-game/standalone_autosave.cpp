// Asks the game for a save and says whether it was written. The request is made on one of the game's script threads (the only
// place the game takes it from); the proof is a new, complete version of the save on disk, or, where no save folder can be found,
// the game's own "saving" state going on and off again.
#include "standalone_autosave.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <string>
#include <vector>
#include "shared/game.h"
#include "shared/hook.h"
#include "shared/log.h"
#include "shared/nativealert.h"

namespace vp::exit_game::autosave {
namespace {
namespace fs = std::filesystem;
constexpr uintptr_t kInterpreter = 0x03DE2550;
constexpr uintptr_t kRequestSave = 0x04461180;   // the game's "request a script save"
constexpr uintptr_t kInProgress = 0x044600C0;    // "a save is in progress"
constexpr uintptr_t kPendingSave = 0x0445F840;   // "an autosave is pending"
const uint8_t kPrologue[] = {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53,
                             0x48, 0x81, 0xEC, 0xD8, 0x04, 0x00, 0x00};
constexpr size_t kStolen = 12;   // the pushes: they need no fixing up when replayed
constexpr ULONGLONG kThreadWaitMs = 15000, kSaveWaitMs = 30000, kStableMs = 400, kIdleMs = 3000, kSampleMs = 50;

enum class Phase { Idle, Pending, Calling, Submitted, Refused };
std::atomic<Phase> g_phase{Phase::Idle};
std::atomic<bool> g_active{false}, g_sawBusy{false};
std::atomic<ULONGLONG> g_idleSince{0}, g_sampledAt{0};
std::atomic<Outcome> g_completed{Outcome::None};

using Interpreter = uint64_t (*)(void*, void*, void*, void*);
Interpreter g_original;

// Keep SEH in a function without C++ objects requiring destruction.
bool invoke(uintptr_t rva, uint64_t& value) {
    alignas(32) uint64_t args[32] = {};
    alignas(32) uint64_t result[16] = {};
    alignas(16) struct { uint64_t* args; uint64_t* result; int32_t count; uint8_t rest[236]; } context{args, result, 0, {}};
    __try {
        reinterpret_cast<void (*)(void*)>(game::base() + rva)(&context);
        value = result[0] & 0xff;   // every one of these answers a bool
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

bool scriptThread(void* thread) {
    uint8_t state = 0;
    uintptr_t frame = 0, slot = 0;
    uint32_t id = 0xffffffff;
    if (!thread || !game::copy(&state, reinterpret_cast<uintptr_t>(thread) + 0x10, 1) || state != 1 ||
        !game::copy(&frame, reinterpret_cast<uintptr_t>(thread) + 0x48, sizeof frame) || !frame)
        return false;
    auto tls = static_cast<uintptr_t>(__readgsqword(0x58));
    return tls && game::copy(&slot, tls, sizeof slot) && slot && game::copy(&id, slot + 0x1454, sizeof id) && id != 0xffffffff;
}

// Runs for every script the game runs; it does something only while a save is wanted.
void onScript(void* thread) {
    static thread_local bool inside = false;
    const Phase phase = g_phase.load();
    if (inside || (phase != Phase::Pending && phase != Phase::Submitted) || !scriptThread(thread)) return;
    const ULONGLONG now = GetTickCount64();
    if (now - g_sampledAt.load() < kSampleMs) return;
    g_sampledAt = now;
    inside = true;
    uint64_t busy = 0, pending = 0;
    if (invoke(kInProgress, busy) && invoke(kPendingSave, pending)) {
        if (phase == Phase::Submitted) {
            if (busy || pending) { g_sawBusy = true; g_idleSince = 0; }
            else if (!g_idleSince) g_idleSince = now;
        } else if (!busy && !pending) {   // not while the game is saving already
            Phase expected = Phase::Pending;
            if (g_phase.compare_exchange_strong(expected, Phase::Calling)) {
                uint64_t accepted = 0;
                const bool ok = invoke(kRequestSave, accepted);
                log("autosave: save requested, the game answered %s", !ok ? "with a fault" : accepted ? "yes" : "no");
                g_phase = ok && accepted ? Phase::Submitted : Phase::Refused;
            }
        }
    }
    inside = false;
}

uint64_t interpreterDetour(void* thread, void* b, void* c, void* d) {
    nativealert::pump();
    onScript(thread);
    return g_original(thread, b, c, d);
}

bool setup() {
    static int state = -1;
    if (state >= 0) return state == 1;
    if (!game::base()) return false;
    // Another mod may have hooked the interpreter first: installOrChain keeps both.
    state = hook::installOrChain(game::base() + kInterpreter, kPrologue, kStolen, reinterpret_cast<void*>(&interpreterDetour),
                                 reinterpret_cast<void**>(&g_original));
    log(state ? "autosave: script hook installed" : "autosave: the script hook could not be installed");
    return state == 1;
}

using Snapshot = std::map<std::wstring, std::pair<long long, uintmax_t>>;
fs::path environmentPath(const wchar_t* name) {
    wchar_t buf[32768]{};
    DWORD n = GetEnvironmentVariableW(name, buf, 32768);
    return n && n < 32768 ? fs::path(buf) : fs::path();
}
std::vector<fs::path> saveRoots;
bool hasLauncherRoot = false;
void discoverRoots() {
    saveRoots.clear();
    // A native runner can live in the cache while the launcher keeps player data on another drive.
    // Only this title's save folder may confirm the request, even if the first save creates it.
    const auto data = environmentPath(L"LARP_DATA_DIR");
    hasLauncherRoot = data.is_absolute();
    if (hasLauncherRoot) {
        saveRoots.push_back(data / L"7952987A" / L"saves");
        log("autosave: using the title's save folder in the launcher's data folder");
        return;
    }

    auto add = [](const fs::path& p) {
        std::error_code ec;
        if (!p.is_absolute() || !fs::is_directory(p, ec)) return;
        for (const auto& existing : saveRoots) if (existing == p) return;
        saveRoots.push_back(p);
    };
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
    scanAppData(environmentPath(L"LOCALAPPDATA"));
    scanAppData(environmentPath(L"APPDATA"));
    // Some standalone runners keep their data beside the executable.
    wchar_t exe[32768]{};
    DWORD size = GetModuleFileNameW(nullptr, exe, 32768);
    if (size && size < 32768) {
        auto dir = fs::path(exe).parent_path();
        scanData(dir / L"data");
        add(dir / L"shared-saves" / L"saves");
    }
    log("autosave: %zu save folders found", saveRoots.size());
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
bool needsManifest(const Snapshot& before) {
    return hasLauncherRoot || !before.empty();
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

void finish(Outcome outcome) {
    g_phase = Phase::Idle;
    g_completed = outcome;
    g_active = false;
}

DWORD WINAPI worker(LPVOID) {
    if (!setup()) { finish(Outcome::Failed); return 0; }
    ensureRoots();
    const Snapshot before = snapshot();
    const bool checkDisk = needsManifest(before);
    log("autosave: %zu save manifests before the request", before.size());
    const ULONGLONG started = GetTickCount64();
    g_phase = Phase::Pending;
    Snapshot candidate;
    ULONGLONG stableSince = 0;
    for (;;) {
        Sleep(200);
        const ULONGLONG now = GetTickCount64();
        const Phase phase = g_phase.load();
        if (phase == Phase::Refused) { finish(Outcome::Failed); return 0; }
        if (phase == Phase::Pending && now - started >= kThreadWaitMs) {
            Phase expected = Phase::Pending;   // claimed, so a late script tick cannot start a save nobody is waiting for
            if (!g_phase.compare_exchange_strong(expected, Phase::Idle)) continue;
            log("autosave: no script thread took the request");
            finish(Outcome::Failed); return 0;
        }
        if (phase != Phase::Submitted) continue;
        if (!checkDisk) {   // no configured folder or previous autosave to check
            const ULONGLONG idle = g_idleSince.load();
            if (g_sawBusy.load() && idle && now - idle >= kIdleMs) {
                log("autosave: the game finished saving (no save folder to check)");
                finish(Outcome::Observed); return 0;
            }
        } else {
            Snapshot changed;
            for (const auto& item : snapshot()) {
                const auto old = before.find(item.first);
                if (old == before.end() || old->second != item.second) changed.insert(item);
            }
            if (changed.empty() || changed != candidate) { candidate = changed; stableSince = changed.empty() ? 0 : now; }
            else if (now - stableSince >= kStableMs) {
                bool verified = true;
                for (const auto& item : changed) {
                    std::string why, summary;
                    if (verifyContainer(fs::path(item.first), why, summary))
                        log("autosave: verified %ls: %s", item.first.c_str(), summary.c_str());
                    else { verified = false; log("autosave: not verified yet (%s): %ls", why.c_str(), item.first.c_str()); }
                }
                if (verified) { finish(Outcome::Observed); return 0; }
                candidate.clear();
            }
        }
        if (now - started >= kSaveWaitMs) {
            log("autosave: timed out (saving seen: %d)", g_sawBusy.load());
            finish(Outcome::Failed); return 0;
        }
    }
}
}  // namespace

bool request() {
    bool expected = false;
    if (!g_active.compare_exchange_strong(expected, true)) return false;
    g_completed = Outcome::None;
    g_sawBusy = false;
    g_idleSince = 0;
    HANDLE thread = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
    if (!thread) { g_active = false; return false; }
    SetThreadPriority(thread, THREAD_PRIORITY_BELOW_NORMAL);
    CloseHandle(thread);
    return true;
}

Outcome poll() { return g_completed.exchange(Outcome::None); }
}  // namespace vp::exit_game::autosave
