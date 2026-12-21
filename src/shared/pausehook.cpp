// The game builds the pause list from a layout source every time the pause menu opens: the parser is given the source (seven
// children: six rows, then a hidden stack panel), and the widgets are attached a moment later. Two hooks follow that: when the
// parser meets the source, the next few attaches are searched for the container that holds the six row widgets, the sixth of
// them with the Settings label. That container is the list, found at the time it is made, with no search through memory.
// Every read of the game's memory is guarded; a fault turns the hooks off and the caller falls back to searching.
//
// The same two hooks can put rows of ours into that list (addRows): when the parser meets the source, the game's own copy function
// duplicates the Settings row's source and links the copies after it, so the game builds, lays out and animates them as its own. At
// the attach each copy gets its label, and an icon of the game's, in place of the Settings ones. A third hook, on the function that
// routes the commands the pad and the mouse send to the focused widget, lets the caller take the Accept for a row of ours so the
// Settings page the copy would open never opens.
#include "pausehook.h"
#include <windows.h>
#include <atomic>
#include <cstring>
#include <string>
#include "game.h"
#include "hook.h"
#include "log.h"

namespace vp::pausehook {
namespace {
// One game build: the one Vodka runs. The bytes are checked before anything is written.
constexpr uintptr_t kParse = 0x4062610, kAttach = 0x57E5AB0, kIsPanel = 0x593240, kAttr = 0x44FDF0;
constexpr uintptr_t kCopy = 0x40786E0, kInsert = 0x4FB59E0, kRoute = 0x22BEE30;   // copy a source element, link it after another; route a command
constexpr uintptr_t kRowVt = 0x6310470, kTextVt = 0x61A2C90, kTextDerivedVt = 0x61A38E0;
constexpr uint32_t kSettingsLabel = 0x2226FB22u;   // the text hash of the Settings row's label
constexpr size_t kLabelOffset = 0x198, kChildCount = 0x16C, kChildArray = 0x170;
constexpr size_t kSourceFirst = 0x48, kSourceNext = 0x30, kSourceParent = 0x28;   // the layout source's children are a linked list
constexpr uintptr_t kAcceptEventVt = 0x6318160;   // the vtable of the command a press of Accept sends
constexpr size_t kResolvedOffset = 0x190, kStyleFlags = 0x148, kTextureSetOffset = 0x188, kTextureHashOffset = 0x190;
constexpr uintptr_t kIconVt = 0x619DBA0;
constexpr uint64_t kPauseIconSet = 0xF12C8D5E71C5119Bull;   // the texture set of the pause menu's icons
constexpr uint32_t kHighlightLatch = 0x2000;
constexpr int kAttaches = 20;   // attaches searched after the source is met: the one that carries the list is not always the first

const uint8_t kParseBytes[] = {0x55, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0xA8, 0, 0, 0};
const uint8_t kAttachBytes[] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x50, 0x80, 0xB9, 0x7E, 0x01, 0, 0, 0};
const uint8_t kIsPanelBytes[] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x8D, 0x7C, 0x24, 0x24, 0x48, 0x89, 0xCE, 0x48, 0x89, 0xF9};
const uint8_t kAttrBytes[] = {0x48, 0x83, 0xC1, 0x08, 0xE9};
const uint8_t kCopyBytes[] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x89, 0xCF, 0xB9, 0x68, 0, 0, 0};
const uint8_t kInsertBytes[] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x39, 0xCA, 0x74, 0x38, 0x48, 0x89, 0xD6, 0x48, 0x89, 0xCF};
const uint8_t kRouteBytes[] = {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x30, 0x48, 0x89, 0xCF, 0x48, 0x89, 0xD6, 0x8B, 0x49, 0x1C};


using ParseFn = void (*)(void*, void*, void*);
using AttachFn = void (*)(void*, void*, uint8_t);
using PanelFn = void* (*)(void*);
// The pause menu's icons are pictures of one texture set; a widget names the picture by a hash, one for the unselected look and one for
// the selected. A copy of the Settings row starts with the Settings pair, so these are the pairs it is changed from and to.
struct IconPair { uint32_t plain, selected; };
const IconPair kFromSettings = {0xEEEF2841u, 0xB832F9A3u};
const IconPair kIcon[] = {{0, 0}, {0x49F450F8u, 0x93D02962u} /* Game */, {0x0BC80642u, 0xBD1D2485u} /* Quit */};

using AttrFn = void* (*)(void*, const char*);
using CopyFn = void* (*)(void*);
using InsertFn = void (*)(void*, void*);
using RouteFn = int (*)(void*, void*);

ParseFn g_parse;
AttachFn g_attach;
PanelFn g_isPanel;
AttrFn g_findAttr;
CopyFn g_copy;
InsertFn g_insert;
RouteFn g_route;
Row g_rows[4];
int g_rowCount;
bool (*g_accept)();
std::atomic<bool> g_rowsOn{false};
void* g_done[4];   // the sources that got their rows: the parser reads each twice (a sizing pass and a fill pass)
int g_doneAt;
uintptr_t g_base;
bool g_tried, g_installed;
std::atomic<bool> g_ok{false};          // the hooks may act; false after a fault
std::atomic<int> g_looking{0};          // attaches left to search, after the parser met the source
std::atomic<uintptr_t> g_list{0};

template <class T> T rd(const void* base, size_t offset) { return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(base) + offset); }

bool bytesAre(uintptr_t at, const uint8_t* want, size_t n) {
    __try { return memcmp(reinterpret_cast<const void*>(at), want, n) == 0; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

int childCount(void* node) {
    int n = 0;
    for (void* c = rd<void*>(node, kSourceFirst); c && n < 64; c = rd<void*>(c, kSourceNext)) n++;
    return n;
}
void* childAt(void* node, int index) {
    void* c = rd<void*>(node, kSourceFirst);
    for (int i = 0; c && i < index; i++) c = rd<void*>(c, kSourceNext);
    return c;
}

// The list's source: seven children, the first six rows with children of their own, the last a stack panel. The parser is given
// every array of every file the game loads, so most calls end at the first check.
bool isListSource(void* element) {
    __try {
        if (childCount(element) != 7) return false;
        for (int i = 0; i < 6; i++) {
            void* row = childAt(element, i);
            if (!row || childCount(row) == 0) return false;
        }
        void* stack = childAt(element, 6);
        if (!stack || childCount(stack) == 0) return false;
        void* attr = g_findAttr(stack, "type");   // kind 0 = a string value
        if (!attr || rd<uint8_t>(attr, 0x10) != 0) return false;
        const char* type = rd<const char*>(attr, 8);
        return type && strcmp(type, "rage__fwuiStackPanel") == 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// Only a panel has a child list at +0x16C/+0x170; a leaf has other data there.
bool holdsChildren(void* node) { return node && g_isPanel(node) != nullptr; }

bool isStack(void* node) {
    void* attr = node ? g_findAttr(node, "type") : nullptr;
    if (!attr || rd<uint8_t>(attr, 0x10) != 0) return false;
    const char* type = rd<const char*>(attr, 8);
    return type && strcmp(type, "rage__fwuiStackPanel") == 0;
}

// The game finds a row's focus and commands by the name its source gives it, so each copy needs a name of its own. The name is text in a
// buffer the copy owns, so the last two characters are overwritten in place, with "~" and the number of the copy.
bool renameCopy(void* source, void* copy, int number) {
    auto find = [](void* row, char*& bytes, uint32_t& size, uint32_t& room) {
        int n = 0;
        for (void* c = rd<void*>(row, kSourceFirst); c && n < 64; c = rd<void*>(c, kSourceNext), n++) {
            const char* tag = rd<const char*>(c, 0);
            if (!tag || strcmp(tag, "Name") != 0) continue;
            if (!(rd<uint8_t>(c, 0x1a) & 0x20)) return false;   // the text is not held in a buffer of its own
            bytes = rd<char*>(c, 0x50);
            size = rd<uint32_t>(c, 0x58);
            room = rd<uint32_t>(c, 0x5c);
            return bytes && size >= 4 && size <= 256 && room >= size && bytes[size - 1] == 0;
        }
        return false;
    };
    char *from = nullptr, *to = nullptr;
    uint32_t fromSize = 0, toSize = 0, fromRoom = 0, toRoom = 0;
    if (!find(source, from, fromSize, fromRoom) || !find(copy, to, toSize, toRoom) || from == to || fromSize != toSize) return false;
    to[toSize - 3] = '~';
    to[toSize - 2] = static_cast<char>('0' + number % 10);
    return true;
}

// Copies the Settings row's source (the sixth child) once for each row of ours and links the copies after it, before the hidden panel.
void insertRows(void* element) {
    void* source = childAt(element, 5);
    void* previous = source;
    for (int i = 0; source && i < g_rowCount; i++) {
        void* copy = g_copy(source);
        if (!copy) break;
        if (!renameCopy(source, copy, i + 1)) log("pausehook: row %d: the copy could not be given a name of its own", i);
        g_insert(copy, previous);
        previous = copy;
    }
}

bool findLabel(void* node, int depth) {
    if (!node || depth > 8) return false;
    uintptr_t vt = rd<uintptr_t>(node, 0);
    if ((vt == g_base + kTextVt || vt == g_base + kTextDerivedVt) && rd<uint32_t>(node, kLabelOffset) == kSettingsLabel) return true;
    if (!holdsChildren(node)) return false;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return false;
    for (uint32_t i = 0; i < count; i++)
        if (findLabel(children[i], depth + 1)) return true;
    return false;
}

struct Walk { int nodes; void* container; };

void walk(Walk& w, void* node, int depth) {
    if (!node || depth > 32 || w.nodes >= 4096 || w.container) return;
    w.nodes++;
    if (!holdsChildren(node)) return;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return;
    void* sixth = nullptr;
    int rows = 0;
    for (uint32_t i = 0; i < count; i++)
        if (children[i] && rd<uintptr_t>(children[i], 0) == g_base + kRowVt && ++rows == 6) sixth = children[i];
    // The list is the container of six rows or more whose sixth holds the Settings label (the rows after it are ours).
    if (rows >= 6 && findLabel(sixth, 0)) { w.container = node; return; }
    for (uint32_t i = 0; i < count; i++) walk(w, children[i], depth + 1);
}

bool find(Walk& w, void* root) {
    __try { walk(w, root, 0); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// Our rows go into the pause list only: a screen the game loads at boot has a list of the same shape inside a grid, where a copy of the
// Settings row would break the layout. The list's own parent is a stack panel too.
void addRowsTo(void* element) {
    __try {
        for (void* done : g_done) if (done == element) return;
        if (!isStack(rd<void*>(element, kSourceParent))) return;
        g_done[g_doneAt++ % 4] = element;
        insertRows(element);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        g_rowsOn = false;
        log("pausehook: adding the rows faulted, the pause menu is left as the game makes it");
    }
}

void parseDetour(void* parser, void* element, void* destination) {
    if (g_ok && element && isListSource(element)) {
        g_looking = kAttaches;
        if (g_rowsOn) addRowsTo(element);
    }
    g_parse(parser, element, destination);
}

// Every label in a copied row shows our text instead of "Settings"; a label forgets the text it had resolved, so it asks for ours.
void relabel(void* node, uint32_t hash, int depth) {
    if (!node || depth > 8) return;
    uintptr_t vt = rd<uintptr_t>(node, 0);
    if (vt == g_base + kTextVt || vt == g_base + kTextDerivedVt) {
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(node) + kLabelOffset) = hash;
        *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + kResolvedOffset) = 0;
        return;
    }
    if (!holdsChildren(node)) return;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return;
    for (uint32_t i = 0; i < count; i++) relabel(children[i], hash, depth + 1);
}

// The icon of a copied row changes from the Settings pair to another pair of the same texture set.
void reicon(void* node, const IconPair& to, int depth) {
    if (!node || depth > 8) return;
    if (rd<uintptr_t>(node, 0) == g_base + kIconVt) {
        if (rd<uint64_t>(node, kTextureSetOffset) != kPauseIconSet) return;
        uint32_t* hash = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(node) + kTextureHashOffset);
        if (*hash == kFromSettings.plain) *hash = to.plain;
        else if (*hash == kFromSettings.selected) *hash = to.selected;
        return;
    }
    if (!holdsChildren(node)) return;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return;
    for (uint32_t i = 0; i < count; i++) reicon(children[i], to, depth + 1);
}

// The rows after the game's sixth are ours: their label, their icon, and none of the selected look a copy may carry.
void customize(void* list) {
    __try {
        uint32_t count = rd<uint32_t>(list, kChildCount);
        void* const* children = rd<void* const*>(list, kChildArray);
        int ours = 0, seen = 0;
        for (uint32_t i = 0; i < count && ours < g_rowCount; i++) {
            void* row = children[i];
            if (!row || rd<uintptr_t>(row, 0) != g_base + kRowVt || ++seen <= 6) continue;
            const Row& want = g_rows[ours++];
            relabel(row, want.label, 0);
            if (want.icon > 0 && want.icon < static_cast<int>(sizeof kIcon / sizeof kIcon[0])) reicon(row, kIcon[want.icon], 0);
            InterlockedAnd(reinterpret_cast<volatile LONG*>(static_cast<uint8_t*>(row) + kStyleFlags), ~static_cast<LONG>(kHighlightLatch));
        }
        log("pausehook: %d rows of ours in a list of %d", ours, seen);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        g_rowsOn = false;
        log("pausehook: setting up the rows faulted, the pause menu is left as the game makes it");
    }
}

int routeDetour(void* router, void* event) {
    if (g_accept && g_ok) {
        bool accept = false;
        __try { accept = event && rd<uintptr_t>(event, 0) == g_base + kAcceptEventVt; } __except (EXCEPTION_EXECUTE_HANDLER) {}
        if (accept && g_accept()) return 1;
    }
    return g_route(router, event);
}

void attachDetour(void* node, void* root, uint8_t first) {
    if (g_ok && root && g_looking > 0) {
        Walk w = {};
        if (!find(w, root)) {
            g_ok = false;
            log("pausehook: reading the widgets faulted, the pause list is searched for from now on");
        } else if (w.container) {
            g_looking = 0;
            g_list = reinterpret_cast<uintptr_t>(w.container);
            if (g_rowsOn) customize(w.container);
            log("pausehook: the pause list was found as the game built it (%d widgets looked at)", w.nodes);
        } else if (--g_looking == 0) log("pausehook: the pause list was not among the widgets of the attaches after its source");
    }
    g_attach(node, root, first);
}
// Copies n bytes from `at` when they can be read; false on a fault.
bool readBytes(uint8_t* dst, uintptr_t at, size_t n) {
    __try { memcpy(dst, reinterpret_cast<const void*>(at), n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// The entry a jump at `at` reaches: the jump's target, through a jmp[rip+0] relay when there is one. 0 when `at` does not start with a jump.
uintptr_t jumpTarget(uintptr_t at) {
    int32_t rel = 0;
    uint8_t head[5];
    if (!readBytes(head, at, 5) || head[0] != 0xe9) return 0;
    memcpy(&rel, head + 1, 4);
    uintptr_t to = at + 5 + rel;
    uint8_t relay[14];
    if (readBytes(relay, to, 14) && relay[0] == 0xff && relay[1] == 0x25 && !relay[2] && !relay[3] && !relay[4] && !relay[5]) {
        uintptr_t hook;
        memcpy(&hook, relay + 6, 8);
        return hook;
    }
    return to;
}

// Hooks `at`: the build's own code through hook::install, or — when another mod already detoured it — chained through
// hook::installChained so both detours run (ours first, then theirs, then the game).
bool hookOne(uintptr_t at, const uint8_t* expected, size_t expectedLen, size_t stolen, void* detour, void** original) {
    if (bytesAre(at, expected, expectedLen))
        return hook::install(at, expected, stolen, detour, original);
    uintptr_t foreign = jumpTarget(at);
    if (!foreign) {
        log("pausehook: the code at %p is neither the expected bytes nor a jump", reinterpret_cast<void*>(at));
        return false;
    }
    log("pausehook: the code at %p is already detoured (reached via %p); chaining", reinterpret_cast<void*>(at), reinterpret_cast<void*>(foreign));
    return hook::installChained(at, detour, reinterpret_cast<void*>(foreign), original);
}
}  // namespace

bool install() {
    if (g_tried) return g_installed;
    g_base = game::base();
    if (!g_base) return false;
    g_tried = true;
    // isPanel and findAttr are only called, never hooked: a detour on them still runs the game, so they need no check.
    g_isPanel = reinterpret_cast<PanelFn>(g_base + kIsPanel);
    g_findAttr = reinterpret_cast<AttrFn>(g_base + kAttr);
    // The originals are stored before the code is patched, so a detour never finds one missing; the parser goes last.
    g_ok = true;
    g_installed = hookOne(g_base + kAttach, kAttachBytes, sizeof kAttachBytes, 6, reinterpret_cast<void*>(&attachDetour), reinterpret_cast<void**>(&g_attach)) &&
                  hookOne(g_base + kParse, kParseBytes, sizeof kParseBytes, 7, reinterpret_cast<void*>(&parseDetour), reinterpret_cast<void**>(&g_parse));
    if (!g_installed) g_ok = false;
    log(g_installed ? "pausehook: ready, the pause list is noted when the game builds it" : "pausehook: a hook could not be installed, the pause list is searched for instead");
    return g_installed;
}

// The functions that copy and link a source and route a command, checked and the route hooked; once, when rows are first asked for.
bool addRows(const Row* rows, int count) {
    if (!g_installed || count < 1 || count > 4) return false;
    static bool tried, ready;
    if (!tried) {
        tried = true;
        // copy and insert are only called, never hooked: a detour on them still runs the game.
        g_copy = reinterpret_cast<CopyFn>(g_base + kCopy);
        g_insert = reinterpret_cast<InsertFn>(g_base + kInsert);
        ready = hookOne(g_base + kRoute, kRouteBytes, sizeof kRouteBytes, 7, reinterpret_cast<void*>(&routeDetour), reinterpret_cast<void**>(&g_route));
    }
    if (!ready) return false;
    for (int i = 0; i < count; i++) g_rows[i] = rows[i];
    g_rowCount = count;
    g_rowsOn = true;
    return true;
}

bool nativeRows() { return g_rowsOn; }

void refreshLabels() {
    uintptr_t list = g_list;
    if (!list || !g_rowsOn) return;
    __try {
        uint32_t count = rd<uint32_t>(reinterpret_cast<void*>(list), kChildCount);
        void* const* children = rd<void* const*>(reinterpret_cast<void*>(list), kChildArray);
        int ours = 0, seen = 0;
        for (uint32_t i = 0; i < count && ours < g_rowCount; i++) {
            void* row = children[i];
            if (!row || rd<uintptr_t>(row, 0) != g_base + kRowVt || ++seen <= 6) continue;
            relabel(row, g_rows[ours++].label, 0);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
void onAccept(bool (*fn)()) { g_accept = fn; }

uintptr_t list() { return g_list; }
}  // namespace vp::pausehook
