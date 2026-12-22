// Two mods hooking the same function at the same moment must both end up in the chain (src/shared/hook.cpp): every call runs both detours
// once and still returns what the function does. Each round hooks a fresh function from two threads that start together.
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <thread>
#include "shared/hook.h"

namespace {
using Fn = int (*)();
Fn g_origA, g_origB;
int g_a, g_b, g_foreign;
int detourA() { g_a++; return g_origA(); }
int detourB() { g_b++; return g_origB(); }
// Stands in for another mod's hook entry: it is what a foreign patch's jump reaches.
int foreign() { g_foreign++; return 42; }

// Committed executable blocks within a jump's reach of `at`: where a hook's island and trampoline live.
int executableBlocksNear(uintptr_t at) {
    int n = 0;
    uintptr_t from = at > 0x70000000 ? at - 0x70000000 : 0, to = at + 0x70000000;
    for (uintptr_t p = from; p < to;) {
        MEMORY_BASIC_INFORMATION mbi;
        if (!VirtualQuery(reinterpret_cast<void*>(p), &mbi, sizeof mbi)) break;
        if (mbi.State == MEM_COMMIT && mbi.Protect == PAGE_EXECUTE_READWRITE) n++;
        p = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    }
    return n;
}
}  // namespace

int main() {
    const uint8_t code[8] = {0xB8, 42, 0, 0, 0, 0xC3, 0xCC, 0xCC};   // mov eax, 42; ret
    int failed = 0;
    for (int round = 0; round < 300; round++) {
        auto* fn = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        memcpy(fn, code, sizeof code);
        g_a = g_b = 0;
        std::atomic<bool> go{false};
        bool okA = false, okB = false;
        std::thread ta([&] { while (!go) {} okA = vp::hook::installOrChain(reinterpret_cast<uintptr_t>(fn), code, 6, reinterpret_cast<void*>(&detourA), reinterpret_cast<void**>(&g_origA)); });
        std::thread tb([&] { while (!go) {} okB = vp::hook::installOrChain(reinterpret_cast<uintptr_t>(fn), code, 6, reinterpret_cast<void*>(&detourB), reinterpret_cast<void**>(&g_origB)); });
        go = true;
        ta.join();
        tb.join();
        int result = okA && okB ? reinterpret_cast<Fn>(fn)() : -1;
        if (!okA || !okB || result != 42 || g_a != 1 || g_b != 1) {
            printf("round %d: installed %d/%d, result %d, detours ran %d and %d times\n", round, okA, okB, result, g_a, g_b);
            failed++;
        }
        VirtualFree(fn, 0, MEM_RELEASE);
    }
    // A write that does not land leaves nothing behind: the memory made for it is given back.
    auto* fn = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    const uint8_t jump[8] = {0xE9, 0x10, 0, 0, 0, 0xCC, 0xCC, 0xCC};
    memcpy(fn, jump, sizeof jump);
    uint8_t stale[8] = {0xE9, 0x20, 0, 0, 0, 0xCC, 0xCC, 0xCC};   // bytes the code no longer has
    void* original = nullptr;
    int before = executableBlocksNear(reinterpret_cast<uintptr_t>(fn));
    for (int i = 0; i < 50; i++)
        if (vp::hook::installChained(reinterpret_cast<uintptr_t>(fn), stale, reinterpret_cast<void*>(&detourA), nullptr, &original)) { printf("a stale write landed\n"); failed++; }
    int after = executableBlocksNear(reinterpret_cast<uintptr_t>(fn));
    if (after != before) { printf("failed writes left %d blocks behind\n", after - before); failed++; }
    VirtualFree(fn, 0, MEM_RELEASE);
    // Another patch shape: the function starts with jmp[rip+0] and the hook's address after it (FF 25, imm64), as some mods
    // write it. The hook is chained onto all the same, whether the address is the hook itself or a relay to it.
    for (int shape = 0; shape < 2; shape++) {
        auto* target = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        void* entry = reinterpret_cast<void*>(&foreign);
        if (shape == 1) {   // a relay page: jmp[rip+0] to the hook, the address the patch holds
            auto* relay = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
            relay[0] = 0xff; relay[1] = 0x25;
            memset(relay + 2, 0, 4);
            memcpy(relay + 6, &entry, 8);
            entry = relay;
        }
        target[0] = 0xff; target[1] = 0x25;
        memset(target + 2, 0, 4);
        memcpy(target + 6, &entry, 8);
        memset(target + 14, 0x90, 16);
        g_a = g_foreign = 0;
        g_origA = nullptr;
        bool ok = vp::hook::installOrChain(reinterpret_cast<uintptr_t>(target), code, 6, reinterpret_cast<void*>(&detourA), reinterpret_cast<void**>(&g_origA));
        int result = ok ? reinterpret_cast<Fn>(target)() : -1;
        if (!ok || result != 42 || g_a != 1 || g_foreign != 1) {
            printf("ff25 shape %d: installed %d, result %d, detours ran %d and foreign %d\n", shape, ok, result, g_a, g_foreign);
            failed++;
        }
        VirtualFree(target, 0, MEM_RELEASE);
    }
    if (failed) { printf("%d hook checks failed\n", failed); return 1; }
    printf("hook checks passed\n");
    return 0;
}
