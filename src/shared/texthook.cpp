// The game resolves a label's text through one function: it is given the text hash and answers an entry whose method at +8 writes the
// string's address into the record the caller passes. This hook answers a small range of hashes with entries of its own and forwards
// every other hash to the game. The entry also reports the table as found, which is what makes the label count as loaded.
#include "extenderrows.h"
#include "texthook.h"
#include <windows.h>
#include <atomic>
#include <cstring>
#include <string>
#include "game.h"
#include "hook.h"
#include "log.h"

namespace vp::texthook {
namespace {
constexpr uintptr_t kLookup = 0x37580D0;
const uint8_t kLookupBytes[] = {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x78};
constexpr uint32_t kFirst = 0x56504D00;   // our hashes: kFirst + slot
constexpr uint64_t kAnyTable = 0xFFFFFFFEA5B67FD4ull;   // the table id the game's own code stores for a text that was found
constexpr size_t kMaxBytes = 256;

struct Entry {
    const void* const* vtable;
    std::atomic<const char*> text;
};

bool getText(void* self, int, void* record) {
    const char* text = static_cast<Entry*>(self)->text.load(std::memory_order_acquire);
    if (!text || !record) return false;
    memcpy(static_cast<uint8_t*>(record) + 0x18, &text, sizeof text);
    return true;
}
bool other(void*, int, void*) { return false; }
const void* const kVtable[6] = {reinterpret_cast<const void*>(&other), reinterpret_cast<const void*>(&getText), reinterpret_cast<const void*>(&other),
                                reinterpret_cast<const void*>(&other), reinterpret_cast<const void*>(&other), reinterpret_cast<const void*>(&other)};

// A slot is an entry and the address of its text. A new text is a new string, published with one store; the string it replaces is kept (a
// reader may still hold its address), and a slot changes only when the language does.
Entry g_slots[kSlots] = {{kVtable, nullptr}, {kVtable, nullptr}, {kVtable, nullptr}, {kVtable, nullptr},
                         {kVtable, nullptr}, {kVtable, nullptr}, {kVtable, nullptr}, {kVtable, nullptr}};

constexpr uint32_t kSettingsLabel = 0x2226fb22;   // the hash of the Settings entry's label in the pause list
char g_settings[96];
std::atomic<int> g_settingsVersion;

// The words of a text entry, read the way the game reads them; null when it has none. The caller guards the read.
const char* wordsOf(void* entry) {
    auto vtable = *static_cast<const void* const* const*>(entry);
    uint8_t record[0x60] = {};
    if (!reinterpret_cast<bool (*)(void*, int, void*)>(vtable[1])(entry, 0, record)) return nullptr;
    const char* text;
    memcpy(&text, record + 0x18, sizeof text);
    return text;
}

// A script extender's labels are hashes of this range. Ours among them are told by their words, when they are looked up. The extender
// keeps the words a row was asked with, so the lookup of ours is answered here, in the language of now.
constexpr uint32_t kExtenderFirst = 0x4C415251, kExtenderCount = 256;
std::atomic<uint32_t> g_extender[2];

int extenderSlot(uint32_t hash, void* entry) {
    __try {
        const char* words = wordsOf(entry);
        for (int slot = 0; words && slot < 2; slot++) {
            const char* ours = extenderrows::given(slot);   // not the slot's words now, which the language may have changed
            if (ours && strcmp(ours, words) == 0) {
                g_extender[slot] = hash;
                return slot;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return -1;
}

// The game's answer for the Settings label is read the way the game reads it, so the language it shows is known the moment the menu is drawn.
void noteSettings(void* entry) {
    __try {
        const char* text = wordsOf(entry);
        if (!text) return;
        char copy[sizeof g_settings] = {};
        strncpy_s(copy, text, sizeof copy - 1);
        if (strcmp(copy, g_settings) == 0) return;
        g_settingsVersion++;
        memcpy(g_settings, copy, sizeof copy);
        g_settingsVersion++;
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

using LookupFn = void* (*)(void*, uint32_t, uint8_t, void*);
LookupFn g_original;
bool g_tried, g_installed;

void* detour(void* table, uint32_t hash, uint8_t exact, void* found) {
    if (hash >= kFirst && hash < kFirst + kSlots) {
        Entry& entry = g_slots[hash - kFirst];
        if (entry.text.load(std::memory_order_acquire)) {
            __try {
                if (table) *static_cast<uint64_t*>(table) = kAnyTable;
                if (found) *static_cast<uint64_t*>(found) = kAnyTable;
                return &entry;
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
        }
    }
    void* entry = g_original(table, hash, exact, found);
    if (hash == kSettingsLabel && entry) noteSettings(entry);
    if (hash - kExtenderFirst < kExtenderCount && entry) {
        int slot = extenderSlot(hash, entry);
        if (slot >= 0 && g_slots[slot].text.load(std::memory_order_acquire)) return &g_slots[slot];
    }
    return entry;
}
}  // namespace

bool install() {
    if (g_tried) return g_installed;
    uintptr_t base = game::base();
    if (!base) return false;
    g_tried = true;
    g_installed = hook::installOrChain(base + kLookup, kLookupBytes, 6, reinterpret_cast<void*>(&detour), reinterpret_cast<void**>(&g_original));
    log(g_installed ? "texthook: ready" : "texthook: the hook could not be installed");
    return g_installed;
}

const char* settingsText() {
    static char copy[sizeof g_settings];
    for (int tries = 0; tries < 3; tries++) {
        int before = g_settingsVersion;
        if (before & 1) continue;
        memcpy(copy, g_settings, sizeof copy);
        if (before == g_settingsVersion) return copy[0] ? copy : nullptr;
    }
    return nullptr;
}

uint32_t hash(int slot) { return kFirst + slot; }

const char* text(int slot) { return slot >= 0 && slot < kSlots ? g_slots[slot].text.load(std::memory_order_acquire) : nullptr; }

uint32_t extenderHash(int slot) { return slot >= 0 && slot < 2 ? g_extender[slot].load() : 0; }

void resolve(uint32_t hash) {
    if (!g_installed || hash - kExtenderFirst >= kExtenderCount) return;
    uint64_t table = 0, found = 0;
    detour(&table, hash, 0, &found);   // the lookup the menu makes when it draws the label
}

void set(int slot, const wchar_t* text) {
    if (slot < 0 || slot >= kSlots || !text) return;
    int size = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
    if (size <= 1 || size > (int)kMaxBytes) return;
    char* utf8 = new char[size];
    WideCharToMultiByte(CP_UTF8, 0, text, -1, utf8, size, nullptr, nullptr);
    g_slots[slot].text.store(utf8, std::memory_order_release);
}
}  // namespace vp::texthook
