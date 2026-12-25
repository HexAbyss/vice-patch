// The rows asked from a script extender: both or none, and asked again while its table is not there yet.
#include <cstdio>
#include <cstring>
#include "shared/extenderrows.h"

namespace {
int g_added, g_removed, g_failAt;
bool g_published;

int rowAdd(void*, const char*, uint32_t* id) {
    if (++g_added == g_failAt) return 5;
    *id = g_added;
    return 0;
}
int rowRemove(void*, uint32_t) { g_removed++; return 0; }
int get(void* out, uint32_t size) {
    if (!g_published) return 0;
    vp::extenderrows::Api api = {};
    api.size = size;
    api.available = 1;
    api.rowAdd = rowAdd;
    api.rowRemove = rowRemove;
    memcpy(out, &api, size);
    return 1;
}
int fail(const char* what) { printf("extenderrows_test: %s\n", what); return 1; }
}  // namespace

int main() {
    using namespace vp::extenderrows;
    if (takeFrom(get, "Mods", "Exit") || g_added) return fail("took rows from a table not published");
    g_published = true;
    g_failAt = 2;   // the second row is refused
    if (takeFrom(get, "Mods", "Exit") || taken() || g_removed != 1) return fail("kept one row alone");
    g_failAt = 0;
    if (given(1)) return fail("words of rows not taken");
    char exitWords[] = "Exit";
    if (!takeFrom(get, "Mods", exitWords) || !taken() || g_added != 4) return fail("did not ask again");
    exitWords[0] = 'e';   // the caller's buffer moves on to another language
    if (!given(1) || strcmp(given(1), "Exit")) return fail("lost the words it gave");
    if (!takeFrom(get, "Mods", "Exit") || g_added != 4) return fail("asked twice");
    drop();
    if (taken() || g_removed != 3 || takeFrom(get, "Mods", "Exit") || g_added != 4) return fail("kept the rows after drop");
    printf("extenderrows_test: ok\n");
    return 0;
}
