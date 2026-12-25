// A script extender lays out its own pause rows and takes the ones after the game's sixth for them, so rows copied by
// this mod end up with its labels. With it loaded, the rows are asked from it instead; the Accept on them still passes
// through this mod's hook first (see pausehook.cpp), so what they do does not change.
#include "extenderrows.h"
#include <windows.h>
#include <string>
#include "log.h"

namespace vp::extenderrows {
namespace {
enum class State { Untried, Taken, Off };
State g_state;
Api g_api;
uint32_t g_ids[2];
std::string g_words[2];   // as given: the extender's rows keep these words
int g_refused;   // the last status logged
}  // namespace

bool takeFrom(GetApi get, const char* mods, const char* exit) {
    if (g_state != State::Untried) return g_state == State::Taken;
    if (!mods || !exit || !get(&g_api, sizeof g_api)) return false;   // not published yet: asked again with the next list
    if (g_api.size < sizeof g_api || !g_api.available || !g_api.rowAdd || !g_api.rowRemove) {
        g_state = State::Off;
        log("extender: it offers no pause rows, ours are added");
        return false;
    }
    int status = g_api.rowAdd(g_api.ctx, mods, &g_ids[0]);
    if (!status) {
        status = g_api.rowAdd(g_api.ctx, exit, &g_ids[1]);
        if (status) g_api.rowRemove(g_api.ctx, g_ids[0]);
    }
    if (status) {
        if (status != g_refused) log("extender: the pause rows were refused (status %d, thread %lu), ours are added", status, GetCurrentThreadId());
        g_refused = status;
        return false;
    }
    g_words[0] = mods;
    g_words[1] = exit;
    g_state = State::Taken;
    log("extender: the pause rows are asked from it (thread %lu)", GetCurrentThreadId());
    return true;
}

bool take(const char* mods, const char* exit) {
    HMODULE core = GetModuleHandleW(L"vise_core.dll");
    if (!core) return false;
    auto get = reinterpret_cast<GetApi>(GetProcAddress(core, "vise_core_get_gameui_api"));
    return get && takeFrom(get, mods, exit);
}

bool taken() { return g_state == State::Taken; }

const char* given(int row) { return taken() && row >= 0 && row < 2 ? g_words[row].c_str() : nullptr; }

void drop() {
    if (g_state == State::Taken)
        for (uint32_t id : g_ids) g_api.rowRemove(g_api.ctx, id);
    g_state = State::Off;
}
}  // namespace vp::extenderrows
