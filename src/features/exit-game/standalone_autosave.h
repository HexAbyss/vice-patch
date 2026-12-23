#pragma once
namespace vp::exit_game::autosave {
enum class Outcome { None, Observed, Failed };
// One request per explicit selection. Observed means a changed manifest,
// not proof that the game committed a valid save.
bool busy();
// True once the queued native request has been dispatched.
bool submitted();
// True only for a submitted timer-triggered save.
bool normalSaving();
// Prevent a queued request from starting. A native call already submitted must finish.
void cancelBeforeSubmit();
// Exit requests additionally require an observed busy-to-idle cycle.
bool request(bool requireCycle = false);
Outcome poll();
}
