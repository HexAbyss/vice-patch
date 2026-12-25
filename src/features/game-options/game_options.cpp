#include "game_options.h"
#include "shared/log.h"
#include <algorithm>

namespace vp::game_options {
namespace {
int selected = kDefaultChoice;
ULONGLONG elapsed = 0, previous = 0;
bool wasRunning = false;
std::wstring ini() { return logDirectory() + L"VicePatch-GameOptions.ini"; }
}
int choice() { return selected; }
std::wstring label(int index) {
    return std::to_wstring((std::clamp(index, 0, kLastChoice) + 1) * 5) + L" minutes";
}
void resetTimer() { elapsed = previous = 0; wasRunning = false; }
void load() {
    auto path = ini();
    UINT value = GetPrivateProfileIntW(L"GameOptions", L"AutosaveMinutes", 0, path.c_str());
    selected = value >= 5 && value % 5 == 0
        ? (std::min)(static_cast<int>(value / 5) - 1, kLastChoice) : kDefaultChoice;
    resetTimer();
}
void setChoice(int index) {
    if (index < 0 || index > kLastChoice || index == selected) return;
    auto path = ini();
    auto value = std::to_wstring((index + 1) * 5);
    if (!WritePrivateProfileStringW(L"GameOptions", L"AutosaveMinutes", value.c_str(), path.c_str())) {
        log("game-options: could not save autosave interval");
        return;
    }
    selected = index;
    resetTimer();
    log("game-options: autosave interval %d minutes", (selected + 1) * 5);
}
// Pause-menu and unfocused time count. Suspend only while the exit flow
// owns the save request (or before the game has started).
bool due(ULONGLONG now, bool suspended, bool canRequest) {
    if (previous && wasRunning && now >= previous) elapsed += now - previous;
    previous = now;
    wasRunning = !suspended;
    if (suspended || !canRequest) return false;
    ULONGLONG interval = static_cast<ULONGLONG>((selected + 1) * 5) * 60000;
    if (elapsed < interval) return false;
    elapsed = 0; // one attempt per interval
    return true;
}
}
