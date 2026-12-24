#include "shared/game.h"
#include <windows.h>
#include "shared/log.h"

namespace {
// The supported build, as its PE header says (link time and image size).
constexpr uint32_t kBuildStamp = 0x6af783d4, kImageSize = 0x0b06d000;
constexpr uintptr_t kLookPull = 0x00e4e3d0;   // a function whose first bytes identify the build when the header does not
constexpr uint8_t kPrologue[8] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53};
constexpr uintptr_t kFrontend = 0x09848c01, kUserPause = 0x0abbe2e0, kMenuPause = 0x0abbe2e1, kSysPause = 0x07446278,
                    kExtraPause = 0x07453ed0;
constexpr uintptr_t kHudManager = 0x0999abd8, kHudStateVfn = 0x04df8430;
constexpr uint32_t kHudPauseMenu = 0x01c46ad2, kHudShopMenu = 0x4ce02008, kHudTitle = 0xbaab6434;   // joaat hashes of the HUD components
uintptr_t g_base;

template <class T> bool peek(uintptr_t addr, T& out) {
    __try { out = *reinterpret_cast<const volatile T*>(addr); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// Whether n bytes at addr are committed and readable. The scan below touches many images that are smaller than the offset it
// reads, and a read that faults (even a caught one) shows up in Vodka's log as a first-chance exception.
bool readable(uintptr_t addr, size_t n) {
    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery(reinterpret_cast<void*>(addr), &mbi, sizeof mbi)) return false;
    if (mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    return addr + n <= reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
}

bool plausible(uint64_t p) { return p >= 0x10000 && (p >> 47) == 0 && (p & 3) == 0; }

// The HUD manager keeps its components in a table sorted by hash, 16 bytes an entry. A component shows when its
// state byte says so (the title's own test, as Vodka found it).
// The HUD manager keeps its components in a table sorted by hash, 16 bytes an entry.
uint64_t findComponent(uint32_t hash) {
    uint64_t mgr, entries;
    uint16_t count;
    if (!peek(g_base + kHudManager, mgr) || !plausible(mgr) || !peek(mgr + 0x20, entries) || !peek(mgr + 0x28, count) ||
        count < 1 || count > 4096 || !plausible(entries))
        return 0;
    size_t lo = 0, hi = count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        uint32_t h;
        if (!peek(entries + mid * 16, h)) return 0;
        if (h < hash) { lo = mid + 1; continue; }
        if (h > hash) { hi = mid; continue; }
        uint64_t comp;
        return peek(entries + mid * 16 + 8, comp) && plausible(comp) ? comp : 0;
    }
    return 0;
}

bool hudShows(uint32_t hash) {
    uint64_t mgr, entries;
    uint16_t count;
    if (!peek(g_base + kHudManager, mgr) || !plausible(mgr) || !peek(mgr + 0x20, entries) || !peek(mgr + 0x28, count) ||
        count < 1 || count > 4096 || !plausible(entries))
        return false;
    size_t lo = 0, hi = count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        uint32_t h;
        if (!peek(entries + mid * 16, h)) return false;
        if (h < hash) { lo = mid + 1; continue; }
        if (h > hash) { hi = mid; continue; }
        uint64_t comp, vtbl, fn;
        uint8_t kind;
        uint16_t flag;
        uint32_t vis;
        if (!peek(entries + mid * 16 + 8, comp) || !plausible(comp) || !peek(comp, vtbl) || !plausible(vtbl) ||
            !peek(vtbl + 0x28, fn) || fn != g_base + kHudStateVfn || !peek(comp + 0x3a, kind) || kind != 2 ||
            !peek(comp + 0x38, flag) || flag != 0 || !peek(comp + 0x34, vis))
            return false;
        return (vis & 2) != 0 || (vis & 1) == 0;
    }
    return false;
}

bool headerMatches(uintptr_t base) {
    IMAGE_DOS_HEADER dos;
    IMAGE_NT_HEADERS64 nt;
    return game::copy(&dos, base, sizeof dos) && game::copy(&nt, base + dos.e_lfanew, sizeof nt) &&
           nt.FileHeader.TimeDateStamp == kBuildStamp && nt.OptionalHeader.SizeOfImage == kImageSize;
}

// The header is asked first: other mods hook the game's code (the function checked below among it) and leave the header alone.
// The code still counts, for a launcher that rewrites the header.
bool isGame(uintptr_t base) {
    uint16_t mz;
    if (!readable(base, 2) || !peek(base, mz) || mz != 0x5A4D) return false;
    if (headerMatches(base)) return true;
    if (!readable(base + kLookPull, 8)) return false;
    for (int i = 0; i < 8; i++) {
        uint8_t b;
        if (!peek(base + kLookPull + i, b) || b != kPrologue[i]) return false;
    }
    return true;
}
}  // namespace

namespace game {
uintptr_t base() { return g_base; }

// The memory scans probe tens of thousands of addresses that are not mapped. A caught fault still counts as a first-chance
// exception (Vodka logs each one and the game slows to a crawl), so the region is checked first; each thread remembers the last.
bool copy(void* dst, uintptr_t src, size_t n) {
    thread_local uintptr_t lo, hi;
    for (size_t done = 0; done < n;) {
        uintptr_t at = src + done;
        if (at < lo || at >= hi) {
            MEMORY_BASIC_INFORMATION mbi;
            lo = hi = 0;
            if (!VirtualQuery(reinterpret_cast<void*>(at), &mbi, sizeof mbi) || mbi.State != MEM_COMMIT ||
                (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)))
                return false;
            lo = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
            hi = lo + mbi.RegionSize;
        }
        size_t part = n - done < hi - at ? n - done : hi - at;
        __try { memcpy(static_cast<char*>(dst) + done, reinterpret_cast<const void*>(at), part); }
        __except (EXCEPTION_EXECUTE_HANDLER) { lo = hi = 0; return false; }
        done += part;
    }
    return true;
}
uintptr_t hudComponent(uint32_t hash) { return g_base ? findComponent(hash) : 0; }
// Finds the title's image. It is mapped by Vodka's own loader, so it is not in the module list: look at the start of
// every allocation for a PE header with the right function inside.
bool attach() {
    if (g_base) return true;
    static bool reported;
    if (isGame(0x140000000ull)) return g_base = 0x140000000ull, vp::log("game image at the preferred base"), true;
    MEMORY_BASIC_INFORMATION mbi;
    for (uintptr_t p = 0x10000; p < 0x7FFFFFFE0000ull && VirtualQuery(reinterpret_cast<void*>(p), &mbi, sizeof mbi); p += mbi.RegionSize) {
        uintptr_t at = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
        uint16_t mz;
        if (mbi.State != MEM_COMMIT || mbi.AllocationBase != mbi.BaseAddress || !peek(at, mz) || mz != 0x5A4D) continue;
        if (isGame(at)) return g_base = at, vp::log("game image at %p (header %s)", mbi.BaseAddress, headerMatches(at) ? "matches" : "differs"), true;
        if (!reported) {
            uint8_t b[8] = {};
            if (readable(at + kLookPull, 8)) for (int i = 0; i < 8; i++) peek(at + kLookPull + i, b[i]);
            vp::log("a PE image at %p (type %lx) is not the supported build: bytes at the check %02x %02x %02x %02x %02x %02x %02x %02x",
                    mbi.BaseAddress, mbi.Type, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
        }
    }
    if (!reported) vp::log("no game image found yet"), reported = true;
    return false;
}

bool read(State& s) {
    if (!(g_base && peek(g_base + kFrontend, s.frontend) && peek(g_base + kUserPause, s.userPause) &&
          peek(g_base + kMenuPause, s.menuPause) && peek(g_base + kSysPause, s.sysPause) &&
          peek(g_base + kExtraPause, s.extraPause)))
        return false;
    s.hudPause = hudShows(kHudPauseMenu);
    s.hudShop = hudShows(kHudShopMenu);
    s.hudTitle = hudShows(kHudTitle);
    return true;
}

// The pause menu is the HUD component that Vodka also uses to tell it apart. The other bytes are logged to check this.
bool pauseMenuOpen(const State& s) { return s.hudPause != 0; }
}  // namespace game
