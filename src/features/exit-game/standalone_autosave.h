#pragma once
namespace vp::exit_game::autosave {
enum class Outcome { None, Observed, Failed };
// One request per explicit selection. Observed means a changed manifest,
// not proof that the game committed a valid save.
// Startup, on a worker: finds the save folders and checks the newest autosave on disk (log only).
void prewarm();
bool busy();
// True once the queued native request has been dispatched.
bool submitted();
// True while quitting could cut into the game's save: the request is being handed over, it was handed over less than 2.5 s ago
// (the queueing), a game state is up (queued, pending, writing), or the manifest has changed and is being verified.
bool quitUnsafe();
// True only for a submitted timer-triggered save.
bool normalSaving();
// Prevent a queued request from starting. A native call already submitted must finish.
void cancelBeforeSubmit();
// Exit requests additionally require an observed busy-to-idle cycle.
bool request(bool requireCycle = false);
Outcome poll();
}
