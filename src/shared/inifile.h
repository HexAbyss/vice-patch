// Lays out one section of hexabyss-update.ini so a person who opens the file can tell what each setting does: the keys are grouped under
// a title and a description, each key with its own explanation after the value, with their current values (or the defaults for the ones
// not set yet). See inifile.cpp.
#pragma once
#include <string>

namespace vp::inifile {
struct Key { const wchar_t* name; int def; const char* note; };   // note: what the key does, one line, written after the value; may be null
struct Block { const char* comment; const Key* keys; int count; };   // comment: lines separated by \n, the first one the group's name

// Rewrites [section] of the INI at `path` as the blocks in order, each with its comment; what the section has besides those keys goes last,
// under `otherNote`. The values the file has are kept, other sections are untouched. A section that already has every key and the first
// block's comment is left alone, so what a person added there is not lost. Returns true when the file was written.
bool organize(const std::wstring& path, const char* section, const Block* blocks, int count, const char* otherNote);

// Sets a number in the file without losing the explanation after it ("vignette=60<tab>; the dark edges"), which the Windows INI calls would
// drop. False when the file, the section or the key is not there: the caller then writes it the usual way.
bool setValue(const std::wstring& path, const wchar_t* section, const wchar_t* key, int value);
// The value text of a line, without what follows a ';' and without the spaces around it.
std::string valueOf(const std::string& afterEquals);
}
