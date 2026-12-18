// The game builds the pause list from a layout source every time the pause menu opens: the parser is given the source (seven
// children: six rows, then a hidden stack panel), and the widgets are attached a moment later. Two hooks follow that: when the
// parser meets the source, the next few attaches are searched for the container that holds the six row widgets, the sixth of
// them with the Settings label. That container is the list, found at the time it is made, with no search through memory.
// Every read of the game's memory is guarded; a fault turns the hooks off and the caller falls back to searching.
#include "pausehook.h"
#include <windows.h>
#include <atomic>
#include <cstring>
#include "game.h"
#include "hook.h"
#include "log.h"

namespace vp::pausehook {
namespace {
// One game build: the one Vodka runs. The bytes are checked before anything is written.
constexpr uintptr_t kParse = 0x4062610, kAttach = 0x57E5AB0, kIsPanel = 0x593240, kAttr = 0x44FDF0;
constexpr uintptr_t kRowVt = 0x6310470, kTextVt = 0x61A2C90, kTextDerivedVt = 0x61A38E0;
constexpr uint32_t kSettingsLabel = 0x2226FB22u;   // the text hash of the Settings row's label
constexpr size_t kLabelOffset = 0x198, kChildCount = 0x16C, kChildArray = 0x170;
constexpr size_t kSourceFirst = 0x48, kSourceNext = 0x30;   // the layout source's children are a linked list
constexpr int kAttaches = 20;   // attaches searched after the source is met: the one that carries the list is not always the first

const uint8_t kParseBytes[] = {0x55, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0xA8, 0, 0, 0};
const uint8_t kAttachBytes[] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x50, 0x80, 0xB9, 0x7E, 0x01, 0, 0, 0};
const uint8_t kIsPanelBytes[] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x8D, 0x7C, 0x24, 0x24, 0x48, 0x89, 0xCE, 0x48, 0x89, 0xF9};
const uint8_t kAttrBytes[] = {0x48, 0x83, 0xC1, 0x08, 0xE9};

using ParseFn = void (*)(void*, void*, void*);
using AttachFn = void (*)(void*, void*, uint8_t);
using PanelFn = void* (*)(void*);
using AttrFn = void* (*)(void*, const char*);

ParseFn g_parse;
AttachFn g_attach;
PanelFn g_isPanel;
AttrFn g_findAttr;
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
    // The list is the container of six rows whose sixth holds the Settings label.
    if (rows == 6 && findLabel(sixth, 0)) { w.container = node; return; }
    for (uint32_t i = 0; i < count; i++) walk(w, children[i], depth + 1);
}

bool find(Walk& w, void* root) {
    __try { walk(w, root, 0); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void parseDetour(void* parser, void* element, void* destination) {
    if (g_ok && element && isListSource(element)) g_looking = kAttaches;
    g_parse(parser, element, destination);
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
            log("pausehook: the pause list was found as the game built it (%d widgets looked at)", w.nodes);
        } else if (--g_looking == 0) log("pausehook: the pause list was not among the widgets of the attaches after its source");
    }
    g_attach(node, root, first);
}
}  // namespace

bool install() {
    if (g_tried) return g_installed;
    g_base = game::base();
    if (!g_base) return false;
    g_tried = true;
    if (!bytesAre(g_base + kParse, kParseBytes, sizeof kParseBytes) || !bytesAre(g_base + kAttach, kAttachBytes, sizeof kAttachBytes) ||
        !bytesAre(g_base + kIsPanel, kIsPanelBytes, sizeof kIsPanelBytes) || !bytesAre(g_base + kAttr, kAttrBytes, sizeof kAttrBytes)) {
        log("pausehook: the game's functions are not the expected ones, the pause list is searched for instead");
        return false;
    }
    g_isPanel = reinterpret_cast<PanelFn>(g_base + kIsPanel);
    g_findAttr = reinterpret_cast<AttrFn>(g_base + kAttr);
    // The originals are stored before the code is patched, so a detour never finds one missing; the parser goes last.
    g_ok = true;
    g_installed = hook::install(g_base + kAttach, kAttachBytes, 6, reinterpret_cast<void*>(&attachDetour), reinterpret_cast<void**>(&g_attach)) &&
                  hook::install(g_base + kParse, kParseBytes, 7, reinterpret_cast<void*>(&parseDetour), reinterpret_cast<void**>(&g_parse));
    if (!g_installed) g_ok = false;
    log(g_installed ? "pausehook: ready, the pause list is noted when the game builds it" : "pausehook: a hook could not be installed, the pause list is searched for instead");
    return g_installed;
}

uintptr_t list() { return g_list; }
}  // namespace vp::pausehook
