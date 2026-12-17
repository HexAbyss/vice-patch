// How it works (found with a write watch on the highlight widgets, see features/ui-trace): a row's widgets of three types hold a
// style key at +0x12c. The game's function at 0x669ef0 looks the key up, stores the style at +0x88 and redraws the widget; it
// runs on every selection change. Giving the selected row the keys of an unselected neighbour and calling it makes the game draw
// that row as a plain one. The keys are kept to give the look back.
#include "pausemenu.h"
#include <windows.h>
#include <cstring>
#include <unordered_set>
#include <vector>
#include "game.h"
#include "inputblock.h"
#include "log.h"

namespace vp::pausemenu {
namespace {
constexpr uint32_t kHudPauseMenu = 0x01c46ad2;
constexpr uintptr_t kRefreshState = 0x669ef0;
constexpr uintptr_t kRowWidget = 0x06310470, kHighlight = 0x061a0f90, kContent = 0x0619dba0, kSprite = 0x061a2c90;
constexpr uintptr_t kChildrenCount = 0x16c, kChildren = 0x170;

struct Job { uint64_t widget; uint32_t key; };
Job g_jobs[24], g_saved[24];
int g_savedCount;
volatile LONG g_jobCount, g_jobSeq, g_jobDone;
bool g_hooked;
uintptr_t g_base, g_end;

bool copyMem(void* dst, uintptr_t src, size_t n) {
    __try { memcpy(dst, reinterpret_cast<const void*>(src), n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
template <class T> bool peek(uintptr_t a, T& v) { return copyMem(&v, a, sizeof v); }
bool inImage(uint64_t p) { return p >= g_base && p < g_end; }
bool plausible(uint64_t p) { return p >= 0x10000 && (p >> 47) == 0 && (p & 7) == 0; }

// The pause list: a widget of six or more rows, each with a highlight child first among its own children.
bool isPauseList(uintptr_t w) {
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
            plausible(first) && peek(first, ftbl) && ftbl == g_base + kHighlight && peek(row + 0x155, shown) && shown == 1)
            rows++;
    }
    return rows >= 6;
}

// A breadth-first walk over the pointers in the first 0x200 bytes of the objects reachable from the pause component.
uintptr_t g_list;   // the list found last, checked again before it is used

uintptr_t findList() {
    if (g_list && isPauseList(g_list)) return g_list;
    g_list = 0;
    uintptr_t comp = game::hudComponent(kHudPauseMenu);
    if (!comp) return 0;
    std::vector<uintptr_t> nodes{comp};
    std::unordered_set<uint64_t> seen{comp};
    for (size_t i = 0; i < nodes.size() && nodes.size() < 600000; i++) {
        if (isPauseList(nodes[i])) return g_list = nodes[i];
        uint64_t buf[0x40];
        if (!copyMem(buf, nodes[i], sizeof buf)) continue;
        for (uint64_t p : buf)
            if (plausible(p) && !inImage(p) && seen.insert(p).second) nodes.push_back(p);
    }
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

void prepare() { if (setup()) findList(); }

bool deselect(int row) {
    if (!setup()) return false;
    uintptr_t list = findList();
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
}  // namespace vp::pausemenu
