// The Mods page: a full-screen page drawn like the game's own Settings page (the title at the top left, the mods as tabs under it,
// the selected mod's settings on the left, a note on the selected one on the right, the prompts at the bottom right). It is a
// transparent window over the game's whole window that never takes focus; the feature that owns it keeps the game's input hidden.
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "shared/input.h"

namespace vp::mods_menu::page {
// The kinds of row the game's settings pages have. A heading is a title between groups; the others are settings.
enum class Kind {
    Heading,
    Slider,   // value 0..max, a track with a number
    Toggle,   // value 0 or 1, the word `text` and a switch
    Choice,   // value 0..count-1, the option's name `text` with "n / count" and arrows
    Radio,    // value 0 or 1, a circle with a dot when chosen
};
struct Item {
    Kind kind = Kind::Slider;
    std::wstring name, text;
    int value = 0, max = 10;   // max: a slider's top, a choice's count
    bool enabled = true;       // a disabled row is drawn faint and cannot be selected
    bool compactChoice = false;   // a choice shown as its name between two arrows, without a count
};
struct View {
    std::wstring title;
    std::vector<std::wstring> tabs;
    int tab = 0;
    std::vector<Item> items;
    int selected = 0;          // an index into items; a setting
    std::wstring detailTitle, detailText;
    std::wstring restore, back;   // the prompts
};

bool init();                                            // creates the window on the calling thread
bool visible();
void show(HWND game, const View& view, Device device);  // draws it, again only when the view, the size or the device changed
void hide();
enum class Click { None, Restore, Back, Tab, Row, Slider, Step };
// What was clicked since the last call. `index` is the tab or the row; for a slider `value` is the number the click was on; for a
// step (a choice's arrows, a toggle's switch, a radio) it is -1, +1 or 0 for "the row's own action".
Click click(int& index, int& value);
}
