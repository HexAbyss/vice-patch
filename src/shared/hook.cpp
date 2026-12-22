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

// One atomic 8-byte write at `code`: the jump to `island` over the first five bytes, the next three kept as they are. It only lands when
// the 8 bytes are still `seen`, the ones everything else was built from: other mods hook the same functions at the same moment, and a
// write over a hook that came in between would drop it, or leave a trampoline made from bytes that are no longer there.
bool writeJump(uint8_t* code, uint8_t* island, const uint8_t* seen) {
    int64_t rel = static_cast<int64_t>(reinterpret_cast<uintptr_t>(island)) - static_cast<int64_t>(reinterpret_cast<uintptr_t>(code) + 5);
    DWORD old;
    if (!VirtualProtect(code, 8, PAGE_EXECUTE_READWRITE, &old)) return false;
    uint8_t patch[8];
    memcpy(patch, seen, 8);
    patch[0] = 0xe9;
    int32_t r32 = static_cast<int32_t>(rel);
    memcpy(patch + 1, &r32, 4);
    int64_t was, now;
    memcpy(&was, seen, 8);
    memcpy(&now, patch, 8);
    bool ok = false;
    // Another mod may put the page's protection back between the call above and the write: that is a failed try, not a crash.
    __try { ok = InterlockedCompareExchange64(reinterpret_cast<volatile LONG64*>(code), now, was) == was; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    VirtualProtect(code, 8, old, &old);
    FlushInstructionCache(GetCurrentProcess(), code, 8);
    vp::log("hook: %s at %p", ok ? "installed" : "the write was beaten by a change", code);
    return ok;
}
}  // namespace

namespace vp::hook {
bool install(uintptr_t target, const uint8_t* expected, size_t stolen, void* detour, void** original) {
    auto* code = reinterpret_cast<uint8_t*>(target);
    uint8_t seen[16];
    memcpy(seen, code, sizeof seen);   // read once: the check, the trampoline and the write all rest on these bytes
    if (stolen < 5 || stolen > 16 || memcmp(seen, expected, stolen) != 0) { vp::log("hook: the code at %p is not what was expected", code); return false; }
    auto* mem = islandFor(target, detour);
    if (!mem) return false;
    // mem: [island: jump to the detour, 14 bytes][trampoline: the stolen bytes, then a jump back]
    uint8_t* tramp = mem + 16;
    memcpy(tramp, seen, stolen);
    absoluteJump(tramp + stolen, target + stolen);
    FlushInstructionCache(GetCurrentProcess(), mem, 64);
    *original = tramp;
    if (writeJump(code, mem, seen)) return true;
    VirtualFree(mem, 0, MEM_RELEASE);   // nothing points here: the write did not land
    return false;
}

// Whether the bytes at a hooked function's start are a jump another mod put there: E9 rel32, or jmp[rip+0] with the hook's
// address after it.
bool isJumpHead(const uint8_t* seen) {
    return seen[0] == 0xe9 || (seen[0] == 0xff && seen[1] == 0x25 && !seen[2] && !seen[3] && !seen[4] && !seen[5]);
}

bool installChained(uintptr_t target, const uint8_t* seen, void* detour, void* callInstead, void** original) {
    auto* code = reinterpret_cast<uint8_t*>(target);
    if (!isJumpHead(seen)) { vp::log("hook: the code at %p is not a jump to chain onto", code); return false; }
    auto* mem = islandFor(target, detour);
    if (!mem) return false;
    *original = callInstead;
    if (writeJump(code, mem, seen)) return true;
    VirtualFree(mem, 0, MEM_RELEASE);   // nothing points here: the write did not land
    return false;
}
}  // namespace vp::hook

namespace {
bool readBytes(uint8_t* dst, uintptr_t at, size_t n) {
    __try { memcpy(dst, reinterpret_cast<const void*>(at), n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// The entry a jump that starts `head` (read from `at`) reaches: the jump's target, through a jmp[rip+0] relay when there is one. 0 when
// `head` does not start with a jump. Two shapes count: E9 rel32, and jmp[rip+0] with the address after it written at the start itself
// (FF 25 00000000, then the imm64) — the way some mods patch a function's first bytes.
uintptr_t jumpTarget(uintptr_t at, const uint8_t* head) {
    uintptr_t to = 0;
    if (head[0] == 0xe9) {
        int32_t rel = 0;
        memcpy(&rel, head + 1, 4);
        to = at + 5 + rel;
    } else if (head[0] == 0xff && head[1] == 0x25 && !head[2] && !head[3] && !head[4] && !head[5]) {
        memcpy(&to, head + 6, 8);
    } else {
        return 0;
    }
    uint8_t relay[14];
    if (readBytes(relay, to, 14) && relay[0] == 0xff && relay[1] == 0x25 && !relay[2] && !relay[3] && !relay[4] && !relay[5]) {
        uintptr_t hook;
        memcpy(&hook, relay + 6, 8);
        return hook;
    }
    return to;
}
}  // namespace

namespace vp::hook {
bool installOrChain(uintptr_t target, const uint8_t* expected, size_t stolen, void* detour, void** original) {
    for (int attempt = 0; attempt < 20; attempt++) {
        uint8_t head[16];   // a jmp[rip+0] patch is 14 bytes: the whole address has to be read to follow it
        if (!readBytes(head, target, sizeof head)) return false;
        bool done;
        if (memcmp(head, expected, stolen < 8 ? stolen : 8) == 0) {
            done = install(target, expected, stolen, detour, original);
        } else {
            uintptr_t foreign = jumpTarget(target, head);
            if (!foreign) {
                vp::log("hook: the code at %p is neither the expected bytes nor a jump", reinterpret_cast<void*>(target));
                return false;
            }
            vp::log("hook: the code at %p is already detoured (reached via %p); chaining", reinterpret_cast<void*>(target), reinterpret_cast<void*>(foreign));
            done = installChained(target, head, detour, reinterpret_cast<void*>(foreign), original);
        }
        if (done) return true;
        Sleep(1);
    }
    return false;
}
}  // namespace vp::hook
