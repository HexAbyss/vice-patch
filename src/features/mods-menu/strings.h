#pragma once

namespace vp::mods_menu::strings {
struct Text {
    const wchar_t* section;      // the heading above the filters
    const wchar_t* names[5];     // the filters, in the order of filters::Id
    const wchar_t* notes[5];     // what each one does
    const wchar_t* scale;        // what the numbers mean, after each note
    const wchar_t* yes;          // the words of a switch
    const wchar_t* no;
    const wchar_t* restore;      // the prompt that puts the selected row back to the game's
    const wchar_t* back;
    const wchar_t* updates;      // the heading above the update setting
    const wchar_t* updatesName;  // the switch that turns the update check on or off
    const wchar_t* updatesNote;  // what it does, and that it takes effect at the next start
};
const Text& get(const wchar_t* locale);   // in the game's language, English when there is no match
}
