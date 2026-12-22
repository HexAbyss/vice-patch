// VicePatch VISE bridge — a VISE plugin (plugins/*.asi) that registers VicePatch's pause-menu rows
// through the host's pause_menu capability and forwards selections into VicePatch.dll.
// When this plugin is loaded, VicePatch skips its own row injection (vp_vise_shim_link).
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include "vise.h"

namespace {

const vise_host_api_v1* g_host;
vise_handle_t g_mods{}, g_exit{};

void forward(int row) {
    HMODULE vp = GetModuleHandleA("VicePatch.dll");
    if (!vp) return;
    typedef void (__cdecl *activate_fn)(int);
    activate_fn f = reinterpret_cast<activate_fn>(GetProcAddress(vp, "vp_vise_activate"));
    if (f) f(row);
}

int32_t VISE_CALL on_select_mods(void*, vise_handle_t) { forward(0); return 1; }
int32_t VISE_CALL on_select_exit(void*, vise_handle_t) { forward(1); return 1; }
int32_t VISE_CALL on_command(void*, vise_handle_t, const vise_pause_command_v1*) { return 0; }

vise_status_t add_entry(const char* label, size_t len, vise_pause_select_fn fn, vise_handle_t* out) {
    vise_pause_entry_desc_v1 desc{};
    desc.size = sizeof(desc);
    desc.flags = 0;
    desc.label = {label, len};
    desc.on_select = fn;
    desc.on_command = on_command;
    desc.user = nullptr;
    return g_host->register_pause_entry(g_host->ctx, &desc, out);
}

} // namespace

extern "C" __declspec(dllexport) vise_status_t __cdecl vise_plugin_init(
    const vise_host_api_v1* host, vise_plugin_info_v1* info) {
    if (!host || host->size < sizeof(vise_host_api_v1) || host->abi_major != VISE_ABI_MAJOR)
        return VISE_ERR_ABI_MISMATCH;
    g_host = host;

    int32_t present = 0;
    static const char kCap[] = "pause_menu";
    vise_str_view_t cap{kCap, sizeof(kCap) - 1};
    if (host->query_capability)
        host->query_capability(host->ctx, cap, &present);
    if (!present || !host->register_pause_entry)
        return VISE_ERR_NOT_SUPPORTED;

    static const char kName[] = "VicePatch bridge";
    static const char kVersion[] = "0.1.0";
    static const char kAuthor[] = "SophieTheDoe";
    info->size = sizeof(*info);
    info->abi_major = VISE_ABI_MAJOR;
    info->abi_minor = VISE_ABI_MINOR;
    info->name = {kName, sizeof(kName) - 1};
    info->version = {kVersion, sizeof(kVersion) - 1};
    info->author = {kAuthor, sizeof(kAuthor) - 1};

    static const char kMods[] = "Mods";
    static const char kExit[] = "Exit game";
    vise_status_t st = add_entry(kMods, sizeof(kMods) - 1, on_select_mods, &g_mods);
    if (st == VISE_OK)
        st = add_entry(kExit, sizeof(kExit) - 1, on_select_exit, &g_exit);
    if (host->log) {
        char msg[160];
        int n = snprintf(msg, sizeof msg,
                         "pause entries: Mods=%u(id=%u,gen=%u) Exit=%u(id=%u,gen=%u) (%s)",
                         vise_handle_valid(g_mods), g_mods.id, g_mods.generation,
                         vise_handle_valid(g_exit), g_exit.id, g_exit.generation, vise_status_name(st));
        vise_str_view_t v{msg, static_cast<size_t>(n)};
        host->log(host->ctx, VISE_LOG_INFO, v);
    }

    // Tell VicePatch.dll to leave the game's own list alone and which entries are ours (their handle ids find the rows).
    if (HMODULE vp = GetModuleHandleA("VicePatch.dll")) {
        typedef void (__cdecl *link_fn)(uint32_t, uint32_t);
        if (link_fn f = reinterpret_cast<link_fn>(GetProcAddress(vp, "vp_vise_shim_link")))
            f(g_mods.id, g_exit.id);
    }
    return st == VISE_OK || st == VISE_ERR_ALREADY_REGISTERED ? VISE_OK : st;
}
