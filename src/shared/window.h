#pragma once
#include <windows.h>

namespace vp {
HWND gameWindow();   // the biggest visible window of this process that is not ours (not made on the mod's thread)

// Asks the game to close, as its window's close button does. A launcher may answer that by destroying the window and making
// another one while the game goes on, so closeDue() says when the process has to be ended: as soon as the window is gone,
// before a new one shows, or 10 seconds after the request when it stays. The mod's loop asks on every turn.
void closeGame(HWND window, ULONGLONG now);
bool closeDue(ULONGLONG now);
}
