#include "shared/input.h"
#include <windows.h>
#include "shared/devices.h"
#include "shared/lastinput.h"

namespace {
vp::Device g_device = vp::Device::KeyboardMouse;
bool g_playStation, g_noted;
volatile bool g_hidePointer;
}

namespace vp {
// The device comes from this mod's own reading (see devices.h). Before any input, a pad that is plugged in counts: a game that starts
// with a pad starts in pad mode. The game's last-input byte is only written to, so its own prompts follow what we found.
void updateInput() {
    devices::start();
    devices::poll();
    devices::Kind kind = devices::last();
    if (kind == devices::Kind::None) kind = devices::plugged();
    Device device = kind == devices::Kind::Xbox || kind == devices::Kind::PlayStation ? Device::Pad : Device::KeyboardMouse;
    bool ps = kind == devices::Kind::PlayStation;
    if (device == g_device && ps == g_playStation && g_noted) return;
    g_noted = true;
    g_device = device;
    g_playStation = ps;
    lastinput::note(device == Device::KeyboardMouse ? lastinput::KeyboardMouse : ps ? lastinput::PlayStationPad : lastinput::Pad);
}
Device lastDevice() { return g_device; }
bool lastPadIsPlayStation() { return g_playStation; }
void hidePointer(bool on) { g_hidePointer = on; }
bool pointerHidden() { return g_hidePointer; }
}  // namespace vp
