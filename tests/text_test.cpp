// The texts the mod shows and the player's saved choices: every language has every text, the locale names pick the right table, the
// game's word for Settings gives back the language it came from, and the INI file keeps (and refuses) what it should.
#include <windows.h>
#include <cstdio>
#include <cwchar>
#include <string>
#include "features/exit-game/strings.h"
#include "features/mods-menu/strings.h"
#include "features/update/strings.h"
#include "shared/gamelang.h"
#include "shared/log.h"
#include "shared/settings.h"

static int g_failed;
#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); g_failed++; } } while (0)

namespace ex = vp::exit_game::strings;
namespace mm = vp::mods_menu::strings;
namespace up = vp::update_feature::strings;

static bool filled(const wchar_t* s) { return s && *s; }
static std::string utf8(const wchar_t* w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    std::string s(n - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
    return s;
}

static void everyLanguageHasEveryText() {
    CHECK(up::count() == 13);
    for (int i = 0; i < up::count(); i++) {
        const wchar_t* code = up::lang(i).code;
        CHECK(filled(code) && filled(up::lang(i).name));
        CHECK(up::indexOf(code) == i);   // each language finds itself
        const ex::Text& e = ex::get(code);
        CHECK(filled(e.row) && filled(e.title) && filled(e.body) && filled(e.yes) && filled(e.no));
        for (const wchar_t* item : e.items) CHECK(filled(item));
        const mm::Text& m = mm::get(code);
        CHECK(filled(m.section) && filled(m.scale) && filled(m.yes) && filled(m.no) && filled(m.restore) && filled(m.back));
        for (int k = 0; k < 5; k++) CHECK(filled(m.names[k]) && filled(m.notes[k]));
        const up::Text& u = up::get(code);
        CHECK(filled(u.title) && filled(u.update) && filled(u.later) && filled(u.installed) && filled(u.newVersion) && filled(u.doneBody) && filled(u.failBody) &&
              filled(u.closeGame) && filled(u.keepPlaying) && filled(u.star) && filled(u.sectionNew) && filled(u.sectionBetter) && filled(u.sectionFix) && filled(u.sectionThanks));
    }
    // out-of-range index falls to the first language, never past the table
    CHECK(wcscmp(up::lang(-1).code, up::lang(0).code) == 0 && wcscmp(up::lang(99).code, up::lang(0).code) == 0);
}

static void localeNamesPickTheRightTable() {
    const ex::Text& en = ex::get(L"en-US");
    CHECK(&ex::get(L"xx-XX") == &en && &ex::get(L"") == &en);                 // unknown: English
    CHECK(&ex::get(L"pt-BR") == &ex::get(L"pt-PT") && &ex::get(L"pt-BR") != &en);
    CHECK(&ex::get(L"PT-br") == &ex::get(L"pt-BR"));                           // case does not matter
    CHECK(&ex::get(L"es-MX") == &ex::get(L"es-ES"));
    CHECK(!wcscmp(ex::get(L"zh-TW").row, ex::get(L"zh-Hant").row) && !wcscmp(ex::get(L"zh-TW").row, ex::get(L"zh-HK").row));
    CHECK(wcscmp(ex::get(L"zh-CN").row, ex::get(L"zh-TW").row) != 0 && &ex::get(L"zh-CN") == &ex::get(L"zh-Hans"));
    CHECK(&mm::get(L"zh-TW") != &mm::get(L"zh-CN") && &up::get(L"zh-TW") != &up::get(L"zh-CN"));
    CHECK(up::indexOf(L"zh-HK") == up::indexOf(L"zh-TW") && up::indexOf(L"zh-Hant-TW") == up::indexOf(L"zh-TW"));
    CHECK(up::indexOf(L"zh") == up::indexOf(L"zh-CN") && up::indexOf(L"zh-SG") == up::indexOf(L"zh-CN"));
    CHECK(up::indexOf(L"pt") == up::indexOf(L"pt-BR") || up::indexOf(L"pt") == up::indexOf(L"pt-PT"));
    CHECK(up::indexOf(L"fr-CA") == up::indexOf(L"fr-FR") && up::indexOf(L"de_AT") == up::indexOf(L"de-DE"));
    CHECK(up::indexOf(L"xx-XX") == 0 && up::indexOf(L"") == 0);
    CHECK(up::indexOf(L"frx") == 0);   // a longer word that only starts like a language is not that language
}

static void theGameWordsGiveTheirLanguage() {
    // The game's own word for Settings, as each exit table writes it, must come back as that table's language, so a game in that
    // language gets its own texts. A language the detector words differently gives no answer, and is listed here on purpose.
    for (int i = 0; i < up::count(); i++) {
        const wchar_t* code = up::lang(i).code;
        if (!wcscmp(code, L"ja-JP") || !wcscmp(code, L"zh-TW")) continue;   // the same word: see below
        std::string word = utf8(ex::get(code).items[5]);
        vp::gamelang::fromText(word.c_str());
        const wchar_t* got = vp::gamelang::detected();
        bool same = got && ex::get(got).items[5] == ex::get(code).items[5];   // the same table, es-MX and es-ES being one
        if (!same) printf("note: the Settings word of %ls (\"%s\") is detected as %ls\n", code, word.c_str(), got ? got : L"nothing");
        CHECK(same);
    }
    // Japanese and Traditional Chinese write Settings alike, so the word alone says neither; the answer of the others stays.
    const wchar_t* kept = vp::gamelang::detected();
    std::string shared = utf8(ex::get(L"ja-JP").items[5]);
    CHECK(shared == utf8(ex::get(L"zh-TW").items[5]));
    vp::gamelang::fromText(shared.c_str());
    CHECK(vp::gamelang::detected() == kept);
    vp::gamelang::fromText(nullptr);        // nothing to read: the last answer stays
    const wchar_t* before = vp::gamelang::detected();
    vp::gamelang::fromText("not a word the game uses");
    CHECK(vp::gamelang::detected() == before);
    CHECK(!vp::gamelang::failed());
}

static void settingsKeepTheChoices() {
    wchar_t dir[MAX_PATH];
    GetCurrentDirectoryW(MAX_PATH, dir);   // test.bat runs from the repository root; the build folder is not tracked
    std::wstring folder = std::wstring(dir) + L"\\build\\test\\settings\\";
    CreateDirectoryW((std::wstring(dir) + L"\\build\\test").c_str(), nullptr);
    CreateDirectoryW(folder.c_str(), nullptr);
    DeleteFileW((folder + vp::settings::kFile).c_str());
    vp::openLog(folder.c_str());
    using namespace vp::settings;
    CHECK(language() == "");
    setLanguage("pt-BR");
    CHECK(language() == "pt-BR");
    setLanguage("pt BR; rm");                       // not a locale name: ignored, the old one stays
    CHECK(language() == "pt-BR");
    setLanguage("0123456789abcdefg");               // too long
    CHECK(language() == "pt-BR");
    setLanguage("");                                // back to following the game
    CHECK(language() == "");
    WritePrivateProfileStringW(L"HexAbyss", L"language", L"../../x y", (folder + kFile).c_str());   // edited by hand
    CHECK(language() == "");

    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 7);     // missing: the fallback
    setInt(L"Mod", L"n", 3);
    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 3);
    setInt(L"Mod", L"n", 11);
    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 7);     // out of range counts as not set
    setInt(L"Mod", L"n", -1);
    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 7);
    setInt(L"Mod", L"n", 0);
    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 0);     // the bounds are inclusive
    setInt(L"Mod", L"n", 10);
    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 10);
    setInt(L"Other", L"n", 5);
    CHECK(getInt(L"Mod", L"n", 7, 0, 10) == 10 && getInt(L"Other", L"n", 7, 0, 10) == 5);   // sections do not mix

    CHECK(!starAsked("A") && !starAsked("B"));
    setStarAsked("A");
    CHECK(starAsked("A") && !starAsked("B"));
    CHECK(language() == "");                        // other keys untouched

    CHECK(gameLanguage(L"pt-BR") == L"");
    setGameLanguage(L"pt-BR", L"en-US");
    CHECK(gameLanguage(L"pt-BR") == L"en-US");
    CHECK(gameLanguage(L"es-ES") == L"");           // the launcher was set to another language since
    setGameLanguage(L"pt-BR", L"pt-BR");            // the two agree again: nothing is kept
    CHECK(gameLanguage(L"pt-BR") == L"");

    DeleteFileW((folder + kFile).c_str());
    RemoveDirectoryW(folder.c_str());
}

int main() {
    everyLanguageHasEveryText();
    localeNamesPickTheRightTable();
    theGameWordsGiveTheirLanguage();
    settingsKeepTheChoices();
    if (g_failed) { printf("%d checks failed\n", g_failed); return 1; }
    printf("text and settings checks passed\n");
    return 0;
}
