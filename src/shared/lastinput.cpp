// The launcher keeps the kind of the last input in one byte (1 keyboard and mouse, 2 an Xbox or generic pad, 3 a PlayStation pad) and
// the game's prompts follow it. It is set from the launcher's own reading of the host's pads, so input that this DLL adds to what the
// game reads never reaches it. The byte has no name in the executable, but the code that sets it stores 1, 2 and 3 to the same
// address with `mov byte ptr [rip+disp], imm8`, and no other address gets all three: that is how it is found.
#include "lastinput.h"
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <map>
#include <set>
#include "log.h"

namespace vp::lastinput {
namespace {
uint8_t* g_byte;
bool g_tried;

uint8_t* find() {
    auto* base = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
    auto* sec = IMAGE_FIRST_SECTION(nt);
    const uint8_t *textAt = nullptr, *dataLo = nullptr, *dataHi = nullptr;
    size_t textSize = 0;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (!memcmp(sec[i].Name, ".text", 6)) { textAt = base + sec[i].VirtualAddress; textSize = sec[i].Misc.VirtualSize; }
        if (!memcmp(sec[i].Name, ".data", 6)) { dataLo = base + sec[i].VirtualAddress; dataHi = dataLo + sec[i].Misc.VirtualSize; }
    }
    if (!textAt || !dataLo) return nullptr;
    std::map<const uint8_t*, std::set<int>> stores;
    for (size_t i = 0; i + 7 <= textSize; i++) {
        if (textAt[i] != 0xC6 || textAt[i + 1] != 0x05 || textAt[i + 6] < 1 || textAt[i + 6] > 3) continue;
        int32_t rel;
        memcpy(&rel, textAt + i + 2, 4);
        const uint8_t* target = textAt + i + 7 + rel;
        if (target >= dataLo && target < dataHi) stores[target].insert(textAt[i + 6]);
    }
    uint8_t* found = nullptr;
    for (auto& [target, kinds] : stores) {
        if (kinds.size() != 3) continue;
        if (found) return nullptr;   // not unique: the launcher's code is not what this was written for
        found = const_cast<uint8_t*>(target);
    }
    return found;
}
}  // namespace

void watch() {
    static int last = -1;
    if (!g_tried) { g_tried = true; g_byte = find(); log(g_byte ? "lastinput: the launcher's byte is at %p" : "lastinput: the launcher's last-input byte was not found%p", g_byte); }
    if (g_byte && *g_byte != last) { last = *g_byte; log("lastinput: the byte is now %d", last); }
}

int value() {
    watch();   // finds the byte on the first call and logs each change
    return g_byte ? *g_byte : -1;
}

void note(Kind kind) {
    if (!g_tried) {
        g_tried = true;
        g_byte = find();
        if (g_byte) log("lastinput: the launcher's byte is at %p (now %u)", g_byte, *g_byte);
        else log("lastinput: the launcher's last-input byte was not found, the prompts are left as they are");
    }
    if (g_byte && *g_byte <= 3) *g_byte = (uint8_t)kind;
}
}  // namespace vp::lastinput
