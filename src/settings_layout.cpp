#include "settings_layout.h"
#include "features/filters/filters.h"
#include "shared/inifile.h"
#include "shared/log.h"
#include "shared/settings.h"

namespace vp {
// The Vice Patch section: one block per kind of setting, each with a comment that says what it is. A feature that keeps a new setting there
// adds its block here, so the file stays readable without opening the game.
void organizeSettings(const std::wstring& dir) {
    using inifile::Block;
    using inifile::Key;
    const Key updates[] = {{settings::kUpdatesKey, 1, "1 = look (the default), 0 = make no request at all. It counts from the next time the game starts."}};
    const Key filter[] = {
        {filters::key(filters::Vignette), 100, "The dark edges and the darker top of the screen."},
        {filters::key(filters::ColourFilter), 100, "The warm yellow-green tint over the picture."},
        {filters::key(filters::FilmGrain), 100, "The grain some of the game's screen effects add."},
        {filters::key(filters::LensEffects), 100, "Colour fringes at the edges and lens distortion that some of the game's effects add."},
        {filters::key(filters::HeatHaze), 100, "The shimmer over hot roads and ground in the sun."},
    };
    const Block blocks[] = {
        {"Updates\nWhether the mod looks for a new version when the game starts. This is also a switch on the Mods page.", updates, 1},
        {"Screen filters\nHow much of each of the game's screen effects is kept, from 0 (removed) to 100 (the game's own, the default).\n"
         "These are also sliders on the Mods page.", filter, filters::Count},
    };
    if (inifile::organize(dir + settings::kFile, "Vice Patch", blocks, 2,
                          "Kept by the mod, no need to edit\nlater: until when (seconds since 1970) the update page is not shown again after \"Later\".\n"
                          "star: 1 once the page has offered to open the repository.\n"
                          "gameLanguage.<launcher's language>: the language the game showed, while it is another one."))
        log("settings: the Vice Patch section of %ls was laid out", settings::kFile);
}
}  // namespace vp
