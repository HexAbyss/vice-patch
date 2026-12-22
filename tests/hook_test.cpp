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
int g_a, g_b;
int detourA() { g_a++; return g_origA(); }
int detourB() { g_b++; return g_origB(); }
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
    if (failed) { printf("%d of 300 rounds failed\n", failed); return 1; }
    printf("hook checks passed\n");
    return 0;
}
