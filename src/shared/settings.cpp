#include "settings.h"
#include <windows.h>
#include <cstring>
#include "shared/inifile.h"
#include "shared/log.h"

namespace vp::settings {
namespace {
std::wstring file() { return logDirectory() + kFile; }
bool safeLocale(const std::string& s) {
    if (s.size() > 16) return false;
    for (char c : s) if (!(isalnum((unsigned char)c) || c == '-')) return false;
    return true;
}
std::wstring gameLanguageKey(const std::wstring& launcher) { return L"gameLanguage." + launcher; }
}  // namespace

std::wstring gameLanguage(const std::wstring& launcher) {
    wchar_t buf[32];
    GetPrivateProfileStringW(L"Vice Patch", gameLanguageKey(launcher).c_str(), L"", buf, 32, file().c_str());
    std::string s;
    for (const wchar_t* p = buf; *p; p++) s += (*p < 128) ? (char)*p : '?';
    return safeLocale(s) ? std::wstring(buf) : L"";
}

void setGameLanguage(const std::wstring& launcher, const std::wstring& game) {
    const std::wstring keep = game == launcher ? L"" : game;
    if (keep == gameLanguage(launcher)) return;
    WritePrivateProfileStringW(L"Vice Patch", gameLanguageKey(launcher).c_str(), keep.empty() ? nullptr : keep.c_str(), file().c_str());
}

std::string language() {
    wchar_t buf[32];
    GetPrivateProfileStringW(L"HexAbyss", L"language", L"", buf, 32, file().c_str());
    std::string s;
    for (const wchar_t* p = buf; *p; p++) s += (*p < 128) ? (char)*p : '?';
    return safeLocale(s) ? s : "";   // the file is the player's to edit: anything odd counts as not set
}

void setLanguage(const std::string& locale) {
    if (!safeLocale(locale)) return;
    std::wstring w(locale.begin(), locale.end());
    WritePrivateProfileStringW(L"HexAbyss", L"language", w.empty() ? nullptr : w.c_str(), file().c_str());
}
int getInt(const wchar_t* section, const wchar_t* key, int fallback, int low, int high) {
    int v = (int)GetPrivateProfileIntW(section, key, fallback, file().c_str());
    return v < low || v > high ? fallback : v;   // the file is the player's to edit: anything odd counts as not set
}

void setInt(const wchar_t* section, const wchar_t* key, int value) {
    if (inifile::setValue(file(), section, key, value)) return;   // keeps the explanation written after the value
    wchar_t text[16];
    swprintf(text, 16, L"%d", value);
    WritePrivateProfileStringW(section, key, text, file().c_str());
}

bool starAsked(const char* mod) {
    std::wstring section(mod, mod + strlen(mod));
    return GetPrivateProfileIntW(section.c_str(), L"star", 0, file().c_str()) == 1;
}

void setStarAsked(const char* mod) {
    std::wstring section(mod, mod + strlen(mod));
    WritePrivateProfileStringW(section.c_str(), L"star", L"1", file().c_str());
}
}  // namespace vp::settings
