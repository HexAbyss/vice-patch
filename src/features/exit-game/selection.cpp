#include "selection.h"
#include "shared/log.h"
#include "shared/pausemenu.h"

namespace vp::exit_game::selection {
int selectedRow(HWND) {
    static int shown = -2;
    int now = pausemenu::selectedRow();
    if (now != shown) { shown = now; log("exit-game: the game's selected row is %d", now); }
    return now;
}
}  // namespace vp::exit_game::selection
