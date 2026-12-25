#include "filters.h"
#include <windows.h>
#include <atomic>
#include <cstdint>
#include "shared/game.h"
#include "shared/hook.h"
#include "shared/log.h"
#include "shared/settings.h"

namespace vp::filters {
namespace {
// The game's timecycle: each frame it copies the weather's values into one array of floats, then applies its modifiers
// (kUpdate). The values a filter is made of are held at their neutral value right after that, and part of the game's own value
// is kept for a filter that is only turned down. Addresses relative to the image of the supported build (shared/game.cpp).
constexpr uintptr_t kUpdate = 0x052a9590, kFrame = 0x0ab48d40, kNames = 0x0764b2c8, kNameCount = 0x0764b2d0;
constexpr uint8_t kUpdateBytes[16] = {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x48, 0xC5, 0xF8, 0x29};
constexpr uint32_t kMaxVars = 8192;   // the game has about 1400; more is a table that is not there

struct Var { const char* name; float neutral; Id filter; };
// The timecycle values by their names in the game's files.
const Var kVars[] = {
    {"postfx_vignette_intensity", 0, Vignette},
    {"postfx_grad_top_col_mult", 1, Vignette}, {"postfx_grad_middle_col_mult", 1, Vignette}, {"postfx_grad_bottom_col_mult", 1, Vignette},
    {"postfx_grad_top_dynamic_mult", 0, Vignette}, {"postfx_grad_middle_dynamic_mult", 0, Vignette}, {"postfx_grad_bot_dynamic_mult", 0, Vignette},
    {"postfx_grad_left_dynamic_mult", 0, Vignette}, {"postfx_grad_center_dynamic_mult", 0, Vignette}, {"postfx_grad_right_dynamic_mult", 0, Vignette},
    {"postfx_grad_dynamic_contrast_heuristic_enable", 0, Vignette},
    {"color_temperature_target", 0, ColourFilter}, {"color_temperature_tint", 0, ColourFilter},
    {"postfx_noise", 0, FilmGrain},
    {"chrom_aberration_coeff", 0, LensEffects}, {"chrom_aberration_coeff2", 0, LensEffects},
    {"lens_dist_coeff", 0, LensEffects}, {"lens_dist_cube_coeff", 0, LensEffects},
    {"hh_ly1_minIntensity", 0, HeatHaze}, {"hh_ly1_maxIntensity", 0, HeatHaze}, {"hh_ly2_minIntensity", 0, HeatHaze}, {"hh_ly2_maxIntensity", 0, HeatHaze},
    {"hh_ly3_minIntensity", 0, HeatHaze}, {"hh_ly3_maxIntensity", 0, HeatHaze}, {"hh_ly4_minIntensity", 0, HeatHaze}, {"hh_ly4_maxIntensity", 0, HeatHaze},
};
constexpr int kVarCount = sizeof kVars / sizeof kVars[0];
const wchar_t* const kKeys[Count] = {L"vignette", L"colourFilter", L"filmGrain", L"lensEffects", L"heatHaze"};
constexpr wchar_t kSection[] = L"Vice Patch";   // the mod's own section of the INI, the one the updater already uses

std::atomic<float> g_kept[Count];       // 0..1
int g_index[kVarCount];                 // each value's place in the frame's array, -1 when the game has none
float* g_frame;
std::atomic<bool> g_ready, g_installed, g_tried;
uint64_t (*g_update)(void*);

uint32_t joaat(const char* s) {   // the game's hash of a name: lower case, one-at-a-time
    uint32_t h = 0;
    for (; *s; s++) { h += (uint8_t)(*s >= 'A' && *s <= 'Z' ? *s + 32 : *s); h += h << 10; h ^= h >> 6; }
    h += h << 3; h ^= h >> 11; h += h << 15;
    return h;
}

// Runs on the game's thread after its own timecycle update. The argument and the result are passed through, because what runs
// behind this may be another mod's hook that needs both.
uint64_t updateDetour(void* self) {
    uint64_t result = g_update(self);
    if (!g_ready.load(std::memory_order_acquire)) return result;
    for (int i = 0; i < kVarCount; i++) {
        float keep = g_kept[kVars[i].filter].load(std::memory_order_relaxed);
        if (keep >= 1.0f || g_index[i] < 0) continue;
        float* cell = g_frame + g_index[i];
        *cell = kVars[i].neutral + keep * (*cell - kVars[i].neutral);
    }
    return result;
}

// Finds each value's place in the game's table of names, which pairs a name hash with a place in the frame's array.
bool resolve(uintptr_t base) {
    struct Entry { uint32_t hash, index; };
    __try {
        const Entry* names = *reinterpret_cast<Entry* const*>(base + kNames);
        uint32_t count = *reinterpret_cast<const uint16_t*>(base + kNameCount);
        if (!names || count == 0 || count > kMaxVars) return false;
        int found = 0;
        for (int v = 0; v < kVarCount; v++) {
            g_index[v] = -1;
            uint32_t hash = joaat(kVars[v].name);
            for (uint32_t i = 0; i < count; i++)
                if (names[i].hash == hash) {
                    if (names[i].index < kMaxVars) { g_index[v] = (int)names[i].index; found++; }
                    break;
                }
        }
        log("filters: %d of %d values found among %u names", found, kVarCount, count);
        return found > 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

bool install(uintptr_t base) {
    if (!resolve(base)) return false;
    g_frame = reinterpret_cast<float*>(base + kFrame);
    // Another mod may have hooked the update already (a script extender does): ours then goes in front of that hook.
    if (hook::installOrChain(base + kUpdate, kUpdateBytes, 6, reinterpret_cast<void*>(&updateDetour), reinterpret_cast<void**>(&g_update)))
        return true;
    log("filters: the game's timecycle update could not be hooked, the filters stay as they are");
    return false;
}

bool init() {
    for (int i = 0; i < Count; i++)
        g_kept[i] = settings::getInt(kSection, kKeys[i], 100, 0, 100) / 100.0f;
    return true;
}

void tick(const Context&) {
    if (g_tried.load()) return;
    // The names are registered while the game starts, so the table can be empty for a while: try again until it is not.
    static ULONGLONG next;
    ULONGLONG now = GetTickCount64();
    if (now < next) return;
    next = now + 1000;
    uintptr_t base = game::base();
    if (!base) return;
    static int attempts;
    if (resolve(base) || ++attempts > 60) {
        g_tried = true;
        if (attempts > 60) { log("filters: the game's table of names did not fill in, the filters stay as they are"); return; }
        if (install(base)) {
            g_installed = true;
            g_ready.store(true, std::memory_order_release);
            log("filters: ready");
        }
    }
}
}  // namespace

int kept(Id id) { return (int)(g_kept[id].load() * 100 + 0.5f); }

void setKept(Id id, int percent) {
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    g_kept[id].store(percent / 100.0f);
    settings::setInt(kSection, kKeys[id], percent);
}

const wchar_t* key(Id id) { return kKeys[id]; }

bool available() { return g_installed.load(); }

const Feature feature = {"filters", init, tick};
}  // namespace vp::filters
