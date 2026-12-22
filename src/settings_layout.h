// How the Vice Patch section of hexabyss-update.ini is laid out for a person who edits the file by hand (see settings_layout.cpp).
#pragma once
#include <string>

namespace vp {
void organizeSettings(const std::wstring& dir);   // dir: the mods folder, with a trailing backslash; call once at the start, before anything reads the file
}
