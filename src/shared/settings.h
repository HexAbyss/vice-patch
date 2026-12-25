// What the player chose, kept for the HexAbyss mods in one INI file in the mods folder (also where the updater remembers "later").
// Each mod keeps its choices in its own section, and only the updater's leader writes the shared one, so two mods never write the same key.
#pragma once
#include <string>

namespace vp::settings {
inline constexpr wchar_t kFile[] = L"hexabyss-update.ini";
inline constexpr wchar_t kUpdatesKey[] = L"updates";   // in a mod's own section: updates=0 turns that mod's update checks off

std::string language();                       // a locale name such as "pt-BR", or "" to follow the game's language
void setLanguage(const std::string& locale);  // "" goes back to following the game

// The language the game showed the last time, kept for each launcher (or system) language and only while the two differ.
std::wstring gameLanguage(const std::wstring& launcher);   // "" when none is kept
void setGameLanguage(const std::wstring& launcher, const std::wstring& game);

int getInt(const wchar_t* section, const wchar_t* key, int fallback, int low, int high);   // a number the player chose, kept in low..high
void setInt(const wchar_t* section, const wchar_t* key, int value);

bool starAsked(const char* mod);              // the page has already offered to star this mod's repository
void setStarAsked(const char* mod);
}
