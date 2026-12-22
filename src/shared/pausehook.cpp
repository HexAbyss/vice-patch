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
constexpr uint32_t kViseLabelOffset = 0x4C415150u;   // a VISE pause row's text label is its entry handle id plus this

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
std::atomic<bool> g_vise{false};   // the rows come from VISE pause_menu entries: nothing is added
uint32_t g_viseIds[2];             // the shim's entry handle ids; a row's text label is id + kViseLabelOffset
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

// The list's source: the first six children rows with children of their own, the last a stack panel, and any rows other mods added
// between them. The parser is given every array of every file the game loads, so most calls end at the first check.
bool isListSource(void* element) {
    __try {
        int n = childCount(element);
        if (n < 7) return false;
        for (int i = 0; i < 6; i++) {
            void* row = childAt(element, i);
            if (!row || childCount(row) == 0) return false;
        }
        void* stack = childAt(element, n - 1);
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

// The game finds a row's focus and commands by the name its source gives it, so each copy needs a name of its own: two rows with one
// name are lit together. The name is text in a buffer the copy owns, so its last two characters are overwritten in place, with "~" and
// a letter that no other row of the list uses (other mods name their copies too, "~1" being a likely choice).
bool nameOf(void* row, char*& bytes, uint32_t& size, uint32_t& room) {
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
}

bool renameCopy(void* source, void* copy, void* list) {
    char *from = nullptr, *to = nullptr;
    uint32_t fromSize = 0, toSize = 0, fromRoom = 0, toRoom = 0;
    if (!nameOf(source, from, fromSize, fromRoom) || !nameOf(copy, to, toSize, toRoom) || from == to || fromSize != toSize) return false;
    for (const char* letter = "VPXKQZJWHB"; *letter; letter++) {
        bool taken = false;
        int n = 0;
        for (void* c = rd<void*>(list, kSourceFirst); c && n < 64 && !taken; c = rd<void*>(c, kSourceNext), n++) {
            char* bytes = nullptr;
            uint32_t size = 0, room = 0;
            taken = c != copy && nameOf(c, bytes, size, room) && size == toSize && bytes[size - 3] == '~' && bytes[size - 2] == *letter;
        }
        if (taken) continue;
        to[toSize - 3] = '~';
        to[toSize - 2] = *letter;
        return true;
    }
    return false;
}

// Copies the Settings row's source (the sixth child) once for each added row and links the copies after the last row, before the
// hidden panel. Other mods put theirs next to Settings, so a mod that counts on the seventh row does not land on these.
void insertRows(void* element) {
    void* source = childAt(element, 5);
    void* previous = childAt(element, childCount(element) - 2);
    for (int i = 0; source && previous && i < g_rowCount; i++) {
        void* copy = g_copy(source);
        if (!copy) break;
        if (!renameCopy(source, copy, element)) log("pausehook: row %d: the copy could not be given a name of its own", i);
        g_insert(copy, previous);
        previous = copy;
    }
}

// Whether a text under `node` has the label `hash`.
bool hasLabel(void* node, uint32_t hash, int depth) {
    if (!node || depth > 8) return false;
    uintptr_t vt = rd<uintptr_t>(node, 0);
    if ((vt == g_base + kTextVt || vt == g_base + kTextDerivedVt) && rd<uint32_t>(node, kLabelOffset) == hash) return true;
    if (!holdsChildren(node)) return false;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return false;
    for (uint32_t i = 0; i < count; i++)
        if (hasLabel(children[i], hash, depth + 1)) return true;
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
    bool settings = false;
    int rows = 0;
    for (uint32_t i = 0; i < count; i++)
        if (children[i] && rd<uintptr_t>(children[i], 0) == g_base + kRowVt && ++rows <= 8 && !settings) settings = hasLabel(children[i], kSettingsLabel, 0);
    // The list is the container of six rows or more with the Settings label among the first eight: another mod may have put a row of its
    // own before Settings, so it is not always the sixth.
    if (rows >= 6 && settings) { w.container = node; return; }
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

struct IconSets { uint64_t set[16]; int count[16]; int n; };

void gatherIcons(void* node, IconSets& s, int depth) {
    if (!node || depth > 8 || s.n >= 16) return;
    if (rd<uintptr_t>(node, 0) == g_base + kIconVt) {
        uint64_t set = rd<uint64_t>(node, kTextureSetOffset);
        for (int i = 0; i < s.n; i++)
            if (s.set[i] == set) { s.count[i]++; return; }
        s.set[s.n] = set;
        s.count[s.n] = 1;
        s.n++;
        return;
    }
    if (!holdsChildren(node)) return;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return;
    for (uint32_t i = 0; i < count; i++) gatherIcons(children[i], s, depth + 1);
}

// A VISE row's picture is the icon widgets of the set that appears twice or more; anything rarer is decoration.
uint64_t rowIconSet(void* row) {
    IconSets s{};
    gatherIcons(row, s, 0);
    for (int i = 0; i < s.n; i++)
        if (s.count[i] >= 2) return s.set[i];
    return 0;
}

// Reicon a VISE row: widgets of the pause menu's set swap the Settings pair for ours; widgets of a foreign set (another
// mod's source rewrite already put its picture on the row) get the game's set and our pair, plain first, selected second.
void reiconVise(void* node, const IconPair& to, uint64_t foreign, int& alt, int depth) {
    if (!node || depth > 8) return;
    if (rd<uintptr_t>(node, 0) == g_base + kIconVt) {
        uint64_t* set = reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + kTextureSetOffset);
        uint32_t* hash = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(node) + kTextureHashOffset);
        if (*set == kPauseIconSet) {
            if (*hash == kFromSettings.plain) *hash = to.plain;
            else if (*hash == kFromSettings.selected) *hash = to.selected;
        } else if (foreign && *set == foreign) {
            *set = kPauseIconSet;
            *hash = (alt++ % 2 == 0) ? to.plain : to.selected;
        }
        return;
    }
    if (!holdsChildren(node)) return;
    uint32_t count = rd<uint32_t>(node, kChildCount);
    void* const* children = rd<void* const*>(node, kChildArray);
    if (!children || count == 0 || count > 512) return;
    for (uint32_t i = 0; i < count; i++) reiconVise(children[i], to, foreign, alt, depth + 1);
}

bool isRow(void* node);

// The rows VISE built for the shim's entries get the game's icons: VISE clones the Settings row for every pause entry,
// icon pair included, and has no way to ask for another. A row is ours when a text widget under it carries the label of
// the entry the shim registered (the entry's handle id plus kViseLabelOffset).
void viseCustomize(void* list) {
    __try {
        uint32_t count = rd<uint32_t>(list, kChildCount);
        void* const* children = rd<void* const*>(list, kChildArray);
        for (uint32_t i = 0; i < count && i < 16; i++) {
            void* row = children[i];
            if (!isRow(row)) continue;
            for (int r = 0; r < 2; r++) {
                uint32_t want = g_viseIds[r] + kViseLabelOffset;
                if (!want || !hasLabel(row, want, 0)) continue;
                uint64_t set = rowIconSet(row);
                uint64_t foreign = set && set != kPauseIconSet ? set : 0;
                int alt = 0;
                reiconVise(row, kIcon[r + 1], foreign, alt, 0);
                InterlockedAnd(reinterpret_cast<volatile LONG*>(static_cast<uint8_t*>(row) + kStyleFlags), ~static_cast<LONG>(kHighlightLatch));
                log("pausehook: vise row %u (entry %u) got the %s icon%s", i, g_viseIds[r], r ? "Quit" : "Game",
                    foreign ? ", over a foreign picture" : "");
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        log("pausehook: giving the VISE rows their icons faulted");
    }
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

bool isRow(void* node) { return node && rd<uintptr_t>(node, 0) == g_base + kRowVt; }

// The added rows are the last ones that still show the Settings label: the game's own comes before them, and the rows other mods added
// have their own text by now. They are found by what they are, not by where they stand, because a mod may put a row anywhere in the
// list, before or after the widgets are attached. Each gets its label (which is also how they are told from the others later), its
// icon, and none of the selected look a copy may carry.
void customize(void* list) {
    __try {
        uint32_t count = rd<uint32_t>(list, kChildCount);
        void* const* children = rd<void* const*>(list, kChildArray);
        void* mine[4];
        int found = 0;
        bool game = false;   // the game's own Settings row stands before the added ones
        for (int i = static_cast<int>(count) - 1; i >= 0 && !game; i--) {
            if (!isRow(children[i]) || !hasLabel(children[i], kSettingsLabel, 0)) continue;
            if (found < g_rowCount) mine[found++] = children[i];
            else game = true;
        }
        if (found < g_rowCount || !game) {
            log("pausehook: %d of the %d added rows were found among the Settings rows of a list of %u, none is changed", found, g_rowCount, count);
            return;
        }
        for (int i = 0; i < g_rowCount; i++) {
            void* row = mine[g_rowCount - 1 - i];
            const Row& want = g_rows[i];
            relabel(row, want.label, 0);
            if (want.icon > 0 && want.icon < static_cast<int>(sizeof kIcon / sizeof kIcon[0])) reicon(row, kIcon[want.icon], 0);
            InterlockedAnd(reinterpret_cast<volatile LONG*>(static_cast<uint8_t*>(row) + kStyleFlags), ~static_cast<LONG>(kHighlightLatch));
        }
        log("pausehook: %d added rows among %u in the list", g_rowCount, count);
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
    void* found = nullptr;
    if (g_ok && root && g_looking > 0) {
        Walk w = {};
        if (!find(w, root)) {
            g_ok = false;
            log("pausehook: reading the widgets faulted, the pause list is searched for from now on");
        } else if (w.container) {
            g_looking = 0;
            g_list = reinterpret_cast<uintptr_t>(w.container);
            found = w.container;
            log("pausehook: the pause list was found as the game built it (%d widgets looked at)", w.nodes);
        } else if (--g_looking == 0) log("pausehook: the pause list was not among the widgets of the attaches after its source");
    }
    g_attach(node, root, first);
    if (found && g_vise) viseCustomize(found);
    else if (found && g_rowsOn) customize(found);   // after the hooks of other mods, so a label they put on an added row does not stay
}
}  // namespace

bool install() {
    if (g_tried) return g_installed;
    g_base = game::base();
    if (!g_base) return false;
    g_tried = true;
    if (!bytesAre(g_base + kIsPanel, kIsPanelBytes, sizeof kIsPanelBytes) || !bytesAre(g_base + kAttr, kAttrBytes, sizeof kAttrBytes)) {
        log("pausehook: the game's functions are not the expected ones, the pause list is searched for instead");
        return false;
    }
    g_isPanel = reinterpret_cast<PanelFn>(g_base + kIsPanel);
    g_findAttr = reinterpret_cast<AttrFn>(g_base + kAttr);
    // The originals are stored before the code is patched, so a detour never finds one missing; the parser goes last.
    g_ok = true;
    g_installed = hook::installOrChain(g_base + kAttach, kAttachBytes, 6, reinterpret_cast<void*>(&attachDetour), reinterpret_cast<void**>(&g_attach)) &&
                  hook::installOrChain(g_base + kParse, kParseBytes, 7, reinterpret_cast<void*>(&parseDetour), reinterpret_cast<void**>(&g_parse));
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
        if (!bytesAre(g_base + kCopy, kCopyBytes, sizeof kCopyBytes) || !bytesAre(g_base + kInsert, kInsertBytes, sizeof kInsertBytes)) {
            log("pausehook: the functions that copy a row are not the expected ones");
        } else {
            g_copy = reinterpret_cast<CopyFn>(g_base + kCopy);
            g_insert = reinterpret_cast<InsertFn>(g_base + kInsert);
            ready = hook::installOrChain(g_base + kRoute, kRouteBytes, 7, reinterpret_cast<void*>(&routeDetour), reinterpret_cast<void**>(&g_route));
        }
    }
    if (!ready) return false;
    for (int i = 0; i < count; i++) g_rows[i] = rows[i];
    g_rowCount = count;
    g_rowsOn = true;
    return true;
}

bool installed() { return g_installed; }

bool nativeRows() { return g_rowsOn; }

void viseRows(uint32_t modsId, uint32_t exitId) {
    g_viseIds[0] = modsId;
    g_viseIds[1] = exitId;
    g_vise = true;
}

void refreshLabels() {
    uintptr_t list = g_list;
    if (!list || !g_rowsOn) return;
    __try {
        uint32_t count = rd<uint32_t>(reinterpret_cast<void*>(list), kChildCount);
        void* const* children = rd<void* const*>(reinterpret_cast<void*>(list), kChildArray);
        for (uint32_t i = 0; i < count; i++)
            for (int r = 0; r < g_rowCount; r++)
                if (isRow(children[i]) && hasLabel(children[i], g_rows[r].label, 0)) relabel(children[i], g_rows[r].label, 0);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

int ownRow(int place) {
    uintptr_t list = g_list;
    if (!list || place < 0 || !g_rowsOn) return -1;
    __try {
        uint32_t count = rd<uint32_t>(reinterpret_cast<void*>(list), kChildCount);
        void* const* children = rd<void* const*>(reinterpret_cast<void*>(list), kChildArray);
        if (static_cast<uint32_t>(place) >= count || !isRow(children[place])) return -1;
        for (int i = 0; i < g_rowCount; i++)
            if (hasLabel(children[place], g_rows[i].label, 0)) return i;
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return -1;
}
void onAccept(bool (*fn)()) { g_accept = fn; }

uintptr_t list() { return g_list; }
}  // namespace vp::pausehook
