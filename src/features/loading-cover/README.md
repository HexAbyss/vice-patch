# loading-cover

The cover is a looping clip (`intro_data.cpp`: H.264, native 1920x1080, scaled to the window, no sound, about 10 seconds, 53 KB) played through Windows' own decoder (Media Foundation, `intro_video.cpp`) and wound back each time it ends. It fades out (one second) the moment the title screen is passed, so the game's own loading screen is already in view when its sound returns; after five minutes it goes regardless. If the clip cannot be played on a machine, the cover shows the title and the patch instead (below).

The game starts on a black screen that lasts a good while before its opening shows. This puts a cover over the game's window from the moment the window exists, so the player sees the Vice Patch title instead: "VICE CITY" fades up letter by letter on a dark panel, and the patch (a tag with palms behind the word PATCH) flies in from the top right and presses onto "CITY". The title's colours drift slowly from pink to violet, the palms sway, and the picture slowly pushes in.

It is not a `Feature`: the loop calls `loading_cover::tick` on every pass, before the game's image is found, because the features only run once the game has started. The cover is a click-through layered window owned by the game's window (see `shared/layered.h`), so it hides when the game is not in front and never takes input. It is drawn with GDI+ about 30 times a second; nothing is stored or written.

It goes away, with a short fade, when the first of these happens: the title screen has come up and been passed (by the player or by skip-start), 15 seconds have passed since the game started, or two minutes have passed. It reads no keys or mouse buttons. It comes once per run of the game.

`[LoadingCover] enabled=0` in `hexabyss-update.ini` turns it off.
