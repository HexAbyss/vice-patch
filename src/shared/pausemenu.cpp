// How it works (found with a write watch on the highlight widgets, see features/ui-trace): a row's widgets of three types hold a
// style key at +0x12c. The game's function at 0x669ef0 looks the key up, stores the style at +0x88 and redraws the widget; it
// runs on every selection change. Giving the selected row the keys of an unselected neighbour and calling it makes the game draw
// that row as a plain one. The keys are kept to give the look back.
#include "pausemenu.h"
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_set>
#include <vector>
#include "game.h"
#include "inputblock.h"
#include "log.h"
#include "pausehook.h"

namespace vp::pausemenu {
namespace {
constexpr uint32_t kHudPauseMenu = 0x01c46ad2;
constexpr uintptr_t kRefreshState = 0x669ef0;
constexpr uintptr_t kRowWidget = 0x06310470, kHighlight = 0x061a0f90, kContent = 0x0619dba0, kSprite = 0x061a2c90;
constexpr uintptr_t kChildrenCount = 0x16c, kChildren = 0x170;
constexpr int kMaxRows = 32;   // the game's six, the added rows, and those of other mods

struct Job { uint64_t widget; uint32_t key; };
Job g_jobs[24], g_saved[24];
int g_savedCount;
volatile LONG g_jobCount, g_jobSeq, g_jobDone;
bool g_hooked;
uintptr_t g_base, g_end;

bool copyMem(void* dst, uintptr_t src, size_t n) {
    return game::copy(dst, src, n);
}
template <class T> bool peek(uintptr_t a, T& v) { return copyMem(&v, a, sizeof v); }
bool inImage(uint64_t p) { return p >= g_base && p < g_end; }
bool plausible(uint64_t p) { return p >= 0x10000 && (p >> 47) == 0 && (p & 7) == 0; }

// The pause list: a widget of six or more rows, each with a highlight child first among its own children.
bool isPauseList(uintptr_t w, bool needShown = true) {
    int32_t count;
    uint64_t vtbl, children;
    if (!peek(w, vtbl) || !inImage(vtbl) || !peek(w + kChildrenCount, count) || count < 6 || count > 64 ||
        !peek(w + kChildren, children) || !plausible(children))
        return false;
    int rows = 0;
    for (int i = 0; i < count; i++) {
        uint64_t row, kids, first, ftbl, rowTbl;
        int32_t n;
        uint8_t shown;
        if (peek(children + i * 8, row) && plausible(row) && peek(row, rowTbl) && rowTbl == g_base + kRowWidget &&
            peek(row + kChildrenCount, n) && n >= 1 && peek(row + kChildren, kids) && plausible(kids) && peek(kids, first) &&
            plausible(first) && peek(first, ftbl) && ftbl == g_base + kHighlight && peek(row + 0x155, shown) && (shown == 1 || !needShown))
            rows++;
    }
    return rows >= 6;
}

// Where the pause list is, as a path of pointer slots from the pause component. A search on a worker thread finds the path
// once (a breadth-first walk over the pointers in the first 0x200 bytes of each object); after that, finding the list is a few
// reads, so the loop can ask on every tick whether the main pause list is on screen, and a submenu (where it is not) shows at once.
constexpr int kMaxPath = 48;
constexpr ULONGLONG kSearchMs = 5000;
struct Path { int n; int slot[kMaxPath]; };
std::mutex g_pathLock;
Path g_path;
bool g_known;
std::atomic<bool> g_searching;
std::atomic<uintptr_t> g_addr;
std::string g_pathInfo;   // the path as found, for the log: each hop's slot and the type of the object it leaves from   // the list as last seen: it stays put while the menu exists, so it is checked first

uintptr_t viaPath() {
    Path p;
    {
        std::lock_guard<std::mutex> lock(g_pathLock);
        if (!g_known) return 0;
        p = g_path;
    }
    uintptr_t at = game::hudComponent(kHudPauseMenu);
    for (int i = 0; at && i < p.n; i++) {
        uint64_t next;
        at = peek(at + p.slot[i] * 8, next) && plausible(next) && !inImage(next) ? next : 0;
    }
    return at && isPauseList(at) ? at : 0;
}

// The list when the main pause list is on screen, else 0: the one the game was seen building (shared/pausehook.cpp), else the address
// last seen if it still is one, else the path from the component.
uintptr_t resolve() {
    uintptr_t built = pausehook::list();
    if (built && built != g_addr && isPauseList(built, false)) g_addr = built;
    uintptr_t a = g_addr;
    if (a && isPauseList(a)) return a;
    a = viaPath();
    if (a) g_addr = a;
    return a;
}

DWORD WINAPI searchThread(void*) {
    ULONGLONG started = GetTickCount64();
    struct Node { uint64_t at; int parent, slot; };
    std::vector<Node> nodes;
    std::unordered_set<uint64_t> seen;
    int found = -1;
    if (uintptr_t comp = game::hudComponent(kHudPauseMenu)) {
        nodes.push_back({comp, -1, 0});
        seen.insert(comp);
    }
    for (size_t i = 0; i < nodes.size() && nodes.size() < 600000 && found < 0; i++) {
        if ((i & 0x3ff) == 0 && GetTickCount64() - started > kSearchMs) break;
        if (isPauseList(nodes[i].at)) { found = (int)i; break; }
        uint64_t buf[0x40];
        if (!copyMem(buf, nodes[i].at, sizeof buf)) continue;
        for (int k = 0; k < 0x40; k++)
            if (plausible(buf[k]) && !inImage(buf[k]) && seen.insert(buf[k]).second) nodes.push_back({buf[k], (int)i, k});
    }
    Path path{};
    for (int at = found; at > 0 && path.n < kMaxPath; at = nodes[at].parent) path.slot[path.n++] = nodes[at].slot;
    bool ok = found >= 0 && (found == 0 || nodes[found].parent >= 0) && path.n < kMaxPath;
    if (ok) {
        std::reverse(path.slot, path.slot + path.n);
        std::lock_guard<std::mutex> lock(g_pathLock);
        g_path = path;
        g_known = true;
        g_pathInfo.clear();
        uint64_t vt = 0;
        for (int at = found, k = path.n; k > 0; at = nodes[at].parent, k--) {
            char b[48];
            peek(nodes[nodes[at].parent].at, vt);
            snprintf(b, sizeof b, " %d:%llx", nodes[at].slot, (unsigned long long)(inImage(vt) ? vt - g_base : 0));
            g_pathInfo = std::string(b) + g_pathInfo;
        }
    }
    if (found >= 0) g_addr = nodes[found].at;
    log("pausemenu: the search for the pause list %s after %llu ms (%zu objects%s)", ok ? "found it" : "found nothing",
        GetTickCount64() - started, nodes.size(), ok ? "" : ", it will try again when the menu is next opened");
    if (ok) { std::lock_guard<std::mutex> lock(g_pathLock); log("pausemenu: the path, as slot:type of the object it leaves from:%s", g_pathInfo.c_str()); }
    g_searching = false;
    return 0;
}

// Pairs the widgets of two rows by position; the three types that carry the selected look are listed with `key(src)`.
void collect(uint64_t dst, uint64_t src, int depth, int& n, bool fromSrc) {
    uint64_t vd, vs;
    if (n >= 24 || !peek(dst, vd) || !peek(src, vs) || vd != vs) return;
    uint64_t rva = vd - g_base;
    uint32_t keyDst, keySrc;
    if ((rva == kHighlight || rva == kContent || rva == kSprite) && peek(dst + 0x12c, keyDst) && peek(src + 0x12c, keySrc)) {
        g_saved[n] = {dst, keyDst};
        g_jobs[n] = {dst, fromSrc ? keySrc : keyDst};
        n++;
    }
    int32_t cd = 0, cs = 0;
    uint64_t kd = 0, ks = 0;
    if (depth >= 5 || !peek(dst + kChildrenCount, cd) || !peek(src + kChildrenCount, cs) || cd != cs || cd < 1 || cd > 16 ||
        !peek(dst + kChildren, kd) || !peek(src + kChildren, ks))
        return;
    for (int i = 0; i < cd; i++) {
        uint64_t d, s;
        if (peek(kd + i * 8, d) && peek(ks + i * 8, s)) collect(d, s, depth + 1, n, fromSrc);
    }
}

LONG fault(EXCEPTION_POINTERS*) { return EXCEPTION_EXECUTE_HANDLER; }

// Runs on the thread that reads the pad, the one the game's own focus code runs on too.
void apply() {
    LONG n = g_jobCount;
    if (!n) return;
    g_jobCount = 0;
    for (LONG i = 0; i < n; i++) {
        __try {
            *reinterpret_cast<uint32_t*>(g_jobs[i].widget + 0x12c) = g_jobs[i].key;
            reinterpret_cast<void (*)(uint64_t, uint8_t)>(g_base + kRefreshState)(g_jobs[i].widget, 1);
        } __except (fault(GetExceptionInformation())) {}
    }
    g_jobDone = g_jobSeq;
}

// Queues what collect() left in g_jobs and waits for the pad thread to run it (the pad is read about 30 times a second).
bool run(int n, bool wait) {
    if (!g_hooked) { inputblock::onGameRead(apply); g_hooked = true; }
    LONG seq = ++g_jobSeq;
    g_jobCount = n;
    if (!wait) return true;
    for (int waited = 0; waited < 300 && g_jobDone != seq; waited += 10) Sleep(10);
    if (g_jobDone != seq) { g_jobCount = 0; log("pausemenu: the pad thread did not run the change"); return false; }
    return true;
}
}  // namespace

bool setup() {
    g_base = game::base();
    if (!g_base) return false;
    IMAGE_NT_HEADERS* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(g_base + reinterpret_cast<IMAGE_DOS_HEADER*>(g_base)->e_lfanew);
    g_end = g_base + nt->OptionalHeader.SizeOfImage;
    return true;
}

bool known() { std::lock_guard<std::mutex> lock(g_pathLock); return g_known || g_addr; }

// For the log, when the list is expected on screen and is not: what each way of finding it says.
void explain() {
    uintptr_t a = g_addr, v = viaPath();
    int32_t count = -1;
    uint64_t children = 0;
    if (a) { peek(a + kChildrenCount, count); peek(a + kChildren, children); }
    int rows = 0;
    for (int i = 0; a && count > 0 && count <= 64 && i < count; i++) {
        uint64_t row;
        uint8_t shown;
        if (peek(children + i * 8, row) && peek(row + 0x155, shown) && shown == 1) rows++;
    }
    {
        Path p;
        { std::lock_guard<std::mutex> lock(g_pathLock); p = g_path; }
        uintptr_t at = game::hudComponent(kHudPauseMenu);
        for (int i = 0; at && i < p.n; i++) {
            uint64_t next = 0;
            bool ok = peek(at + p.slot[i] * 8, next);
            if (!ok || !plausible(next) || inImage(next)) { log("pausemenu: the path breaks at hop %d of %d: slot %d of %p holds %llx", i, p.n, p.slot[i], reinterpret_cast<void*>(at), (unsigned long long)next); break; }
            at = next;
        }
    }
    log("pausemenu: the list is not on screen: last address %p (valid %d, %d children, %d rows shown), by the path %p, component %p",
        reinterpret_cast<void*>(a), a && isPauseList(a), count, rows, reinterpret_cast<void*>(v),
        reinterpret_cast<void*>(game::hudComponent(kHudPauseMenu)));
}

void search() {
    if (!setup() || g_searching.exchange(true)) return;
    HANDLE t = CreateThread(nullptr, 0, searchThread, nullptr, 0, nullptr);
    if (t) CloseHandle(t); else g_searching = false;
}

// The list object still stands (it may be hidden, as it is in a submenu); false once the game has freed it.
bool alive() {
    uintptr_t built = pausehook::list();
    if (built && built != g_addr && isPauseList(built, false)) g_addr = built;
    uintptr_t a = g_addr;
    return a && isPauseList(a, false);
}

bool listVisible() { return (g_base || setup()) && resolve(); }

bool deselect(int row) {
    if (!setup()) return false;
    uintptr_t list = resolve();
    uint64_t rows = 0, to = 0, from = 0;
    int32_t count = 0;
    int ref = row < 5 ? row + 1 : row - 1;
    if (row < 0 || row > 5 || !list || !peek(list + kChildren, rows) || !peek(list + kChildrenCount, count) || count < 6 ||
        !peek(rows + row * 8, to) || !peek(rows + ref * 8, from)) {
        log("pausemenu: no pause list to deselect row %d", row);
        return false;
    }
    int n = 0;
    collect(to, from, 0, n, true);
    g_savedCount = n;
    return n > 0 && run(n, false);   // the pad thread does it within a frame; the caller need not wait
}

void restore() {
    if (!g_savedCount) return;
    memcpy(g_jobs, g_saved, sizeof g_saved);
    int n = g_savedCount;
    g_savedCount = 0;
    run(n, true);
}

// The selected row applies one style key to its highlight child, the other rows apply another. This still works
// when the game's tonemapping no longer leaves the selection bar bright enough for a screen-pixel probe. The list has the game's six
// rows, and the rows of ours after them when the game was given some (shared/pausehook.cpp).
int selectedRow() {
    if (!setup()) return -1;
    uintptr_t list = resolve();
    int32_t count = 0;
    uint64_t rows = 0;
    if (!list || !peek(list + kChildrenCount, count) || count < 6 || !peek(list + kChildren, rows)) return -1;
    uint32_t key[kMaxRows] = {};
    int n = 0;
    for (int i = 0; i < count && i < kMaxRows + 2 && n < kMaxRows; i++) {
        uint64_t row = 0, kids = 0, first = 0, rowTbl = 0, firstTbl = 0;
        int32_t kidCount = 0;
        if (!peek(rows + i * 8, row) || !plausible(row) || !peek(row, rowTbl)) return -1;
        // Standalone text decorations are not selectable pause rows.
        if (n >= 6 && (rowTbl == g_base + 0x61A2C90 || rowTbl == g_base + 0x61A38E0)) continue;
        if (rowTbl != g_base + kRowWidget) {
            if (n < 6) return -1;
            break;
        }
        if (!peek(row + kChildrenCount, kidCount) || kidCount < 1 || !peek(row + kChildren, kids) || !plausible(kids) ||
            !peek(kids, first) || !plausible(first) || !peek(first, firstTbl) || firstTbl != g_base + kHighlight ||
            !peek(first + 0x12c, key[n]))
            return -1;
        n++;
    }
    int selected = -1;
    for (int i = 0; i < n; i++) {
        int same = 0;
        for (int j = 0; j < n; j++) same += key[i] == key[j];
        if (same == 1) {
            if (selected >= 0) return -1;   // two odd keys: the menu is between states
            selected = i;
        } else if (same != n - 1) {
            return -1;                     // e.g. the selection key is being applied to a new row already
        }
    }
    return selected;
}
}  // namespace vp::pausemenu
