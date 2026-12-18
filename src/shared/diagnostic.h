// What the log says about the machine the DLL runs on, so a report shows what else is loaded next to it and whether something may
// conflict (see diagnostic.cpp).
#pragma once

namespace vp::diagnostic {
void startup();        // once, at the start: Windows, the process, the files in the mods folder, the other modules in the process
void gameFound();      // once, when the game image is found: what has been loaded since the start
void stillWaiting();   // once, when the game image has not been found after a while: the same list again, to see what changed
}
