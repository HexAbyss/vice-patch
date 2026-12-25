// Optional VISE plugin entry points in the same binary as VicePatch.
// VISE loads this binary when named VicePatch.asi in its plugins directory.
#include "compat/vise/vise.h"
#include <windows.h>

using ForwardTick = void (VISE_CALL *)(const vise_host_api_v1*);

namespace {
const vise_host_api_v1* host_api = nullptr;
vise_handle_t tick_handle{};
void VISE_CALL tick(void*, double) {
    if (!host_api) return;
    HMODULE patch = GetModuleHandleW(L"VicePatch.dll");
    if (!patch) return; // The runner may load mods after VISE plugins.
    auto forward = reinterpret_cast<ForwardTick>(GetProcAddress(patch, "VicePatchViseTick"));
    if (forward) forward(host_api);
}
}

VISE_PLUGIN_ENTRY(const vise_host_api_v1* host, vise_plugin_info_v1* info) {
    if (!vise_host_compatible(host) || !info || !host->register_tick ||
        !host->invoke_native || !host->target_image) return VISE_ERR_ABI_MISMATCH;
    info->size = sizeof(*info);
    info->abi_major = VISE_ABI_MAJOR;
    info->abi_minor = VISE_ABI_MINOR;
    info->name = {"VicePatch", sizeof("VicePatch") - 1};
    info->version = {"9", 1};
    info->author = {"VicePatch", sizeof("VicePatch") - 1};
    host_api = host;
    auto result = host->register_tick(host->ctx, tick, nullptr, &tick_handle);
    if (result != VISE_OK) host_api = nullptr;

    return result;
}

VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* host) {
    if (host && host->unregister_tick && vise_handle_valid(tick_handle))
        host->unregister_tick(host->ctx, tick_handle);
    host_api = nullptr;
}
