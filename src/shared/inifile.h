// Lays out one section of hexabyss-update.ini so a person who opens the file can tell what each setting does: the keys are grouped under
// comments that explain them, with their current values (or the defaults for the ones not set yet). See inifile.cpp.
#pragma once
#include <string>

namespace vp::inifile {
struct Key { const wchar_t* name; int def; const char* note; };   // note: what the key does, one line, may be null
struct Block { const char* comment; const Key* keys; int count; };   // comment: lines separated by \n, the first one the group's name

// Rewrites [section] of the INI at `path` as the blocks in order, each with its comment; what the section has besides those keys goes last,
// under `otherNote`. The values the file has are kept, other sections are untouched. A section that already has every key and the first
// block's comment is left alone, so what a person added there is not lost. Returns true when the file was written.
bool organize(const std::wstring& path, const char* section, const Block* blocks, int count, const char* otherNote);
}
