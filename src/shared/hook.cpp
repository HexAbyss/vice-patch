#include "shared/hook.h"
#include <windows.h>
#include <cstring>
#include "shared/log.h"

namespace {
// Free memory within a jump's reach (2 GiB) of `nearTo`, for the trampoline and the island.
void* allocateNear(uintptr_t nearTo) {
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    const uintptr_t step = si.dwAllocationGranularity, reach = 0x70000000;
    for (uintptr_t d = step; d < reach; d += step)
        for (int sign : {1, -1}) {
            uintptr_t at = sign > 0 ? nearTo + d : nearTo - d;
            if (sign < 0 && nearTo < d) continue;
            void* p = VirtualAlloc(reinterpret_cast<void*>(at), 64, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
            if (p) return p;
        }
    return nullptr;
}

void absoluteJump(uint8_t* at, uintptr_t to) {   // jmp [rip+0] with the address after it
    const uint8_t code[6] = {0xff, 0x25, 0, 0, 0, 0};
    memcpy(at, code, 6);
    memcpy(at + 6, &to, 8);
}

// The island a detour is reached through: jmp [rip+0] to `detour`. False when none fits in reach.
uint8_t* islandFor(uintptr_t target, void* detour) {
    auto* mem = static_cast<uint8_t*>(allocateNear(target));
    if (!mem) { vp::log("hook: no memory nearTo %p", reinterpret_cast<void*>(target)); return nullptr; }
    absoluteJump(mem, reinterpret_cast<uintptr_t>(detour));
    FlushInstructionCache(GetCurrentProcess(), mem, 16);
    int64_t rel = static_cast<int64_t>(reinterpret_cast<uintptr_t>(mem)) - static_cast<int64_t>(target + 5);
    if (rel > INT32_MAX || rel < INT32_MIN) { vp::log("hook: the island is out of reach"); return nullptr; }
    return mem;
}

// One atomic 8-byte write at `code`: the jump to `island` over the first five bytes, the next three kept as they are.
bool writeJump(uint8_t* code, uint8_t* island) {
    int64_t rel = static_cast<int64_t>(reinterpret_cast<uintptr_t>(island)) - static_cast<int64_t>(reinterpret_cast<uintptr_t>(code) + 5);
    DWORD old;
    if (!VirtualProtect(code, 8, PAGE_EXECUTE_READWRITE, &old)) return false;
    uint8_t patch[8];
    memcpy(patch, code, 8);
    patch[0] = 0xe9;
    int32_t r32 = static_cast<int32_t>(rel);
    memcpy(patch + 1, &r32, 4);
    int64_t was, now;
    memcpy(&was, code, 8);
    memcpy(&now, patch, 8);
    bool ok = InterlockedCompareExchange64(reinterpret_cast<volatile LONG64*>(code), now, was) == was;
    VirtualProtect(code, 8, old, &old);
    FlushInstructionCache(GetCurrentProcess(), code, 8);
    vp::log("hook: %s at %p", ok ? "installed" : "the write was beaten by a change", code);
    return ok;
}
}  // namespace

namespace vp::hook {
bool install(uintptr_t target, const uint8_t* expected, size_t stolen, void* detour, void** original) {
    auto* code = reinterpret_cast<uint8_t*>(target);
    if (stolen < 5 || stolen > 16 || memcmp(code, expected, stolen) != 0) { vp::log("hook: the code at %p is not what was expected", code); return false; }
    auto* mem = islandFor(target, detour);
    if (!mem) return false;
    // mem: [island: jump to the detour, 14 bytes][trampoline: the stolen bytes, then a jump back]
    uint8_t* tramp = mem + 16;
    memcpy(tramp, code, stolen);
    absoluteJump(tramp + stolen, target + stolen);
    FlushInstructionCache(GetCurrentProcess(), mem, 64);
    *original = tramp;
    return writeJump(code, mem);
}

bool installChained(uintptr_t target, void* detour, void* callInstead, void** original) {
    auto* code = reinterpret_cast<uint8_t*>(target);
    if (code[0] != 0xe9) { vp::log("hook: the code at %p is not a jump to chain onto", code); return false; }
    auto* mem = islandFor(target, detour);
    if (!mem) return false;
    *original = callInstead;
    return writeJump(code, mem);
}
}  // namespace vp::hook
