// The two pause rows asked from a script extender, when one is loaded, instead of copied into the list by this mod
// (see extenderrows.cpp).
#pragma once
#include <cstddef>
#include <cstdint>

namespace vp::extenderrows {
// The extender's exported table, up to its two pause row calls; the table only grows at its end.
struct Api {
    uint32_t size, version, available, reserved;
    void* ctx;
    void* before[22];
    int (*rowAdd)(void* ctx, const char* label, uint32_t* id);   // 0 on success; the row goes after Settings in the lists built from then on
    int (*rowRemove)(void* ctx, uint32_t id);
};
static_assert(offsetof(Api, rowAdd) == 200, "the table's layout");
using GetApi = int (*)(void* out, uint32_t size);

bool take(const char* mods, const char* exit);   // game thread: true when the two rows are the extender's, asked now or before
bool takeFrom(GetApi get, const char* mods, const char* exit);   // take() with the table's getter given
bool taken();
const char* given(int row);   // the words row 0 or 1 was asked with; null when the rows are not the extender's
void drop();   // game thread: the rows are given back and not asked for again
}
