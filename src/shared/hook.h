// A small inline hook for functions of the game, to run code on the game's own threads. The target's first bytes are
// checked against the build's before anything is written.
#pragma once
#include <cstddef>
#include <cstdint>

namespace vp::hook {
// Redirects `target` to `detour` (same signature; four integer arguments are passed through). `original` receives a
// function that runs the target's own code. `stolen` is the length of the whole instructions at the start of the target
// (at least 5, and with nothing that depends on its own address); `expected` are those bytes.
bool install(uintptr_t target, const uint8_t* expected, size_t stolen, void* detour, void** original);
// For a target another mod already detoured (its first bytes are a jump): redirects `target` to `detour` the same
// way, but `original` is `callInstead` — the entry the existing jump reaches — so calls run detour, then the other
// mod's hook, then the game. `callInstead` must have the target's signature. `seen` are the 8 bytes at `target` that
// `callInstead` was worked out from; the write fails, and the caller may look again, if they have changed since.
bool installChained(uintptr_t target, const uint8_t* seen, void* detour, void* callInstead, void** original);
// install() when the target still has the build's bytes, installChained() when another mod's jump is there, and again from what is there
// if another mod hooks it while this one does: mods start together and hook the same functions. False when neither fits.
bool installOrChain(uintptr_t target, const uint8_t* expected, size_t stolen, void* detour, void** original);
}
