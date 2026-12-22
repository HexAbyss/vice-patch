// An "Exit game" row under the pause menu's last entry, and a question like the game's own before it closes
// (see README.md in this folder).
#include "exit_game.h"
#include <algorithm>
#include <atomic>
#include "features/mods-menu/mods_menu.h"
#include "overlay.h"
#include "selection.h"
#include "shared/game.h"
#include "shared/gamelang.h"
#include "shared/inputblock.h"
#include "shared/log.h"
#include "shared/pad.h"
#include "shared/pausehook.h"
#include "shared/pausemenu.h"
#include "shared/question.h"
#include "shared/texthook.h"
#include "strings.h"

namespace vp::exit_game {
namespace {
// The game's pause menu slides in; our list waits for it to settle. Tune this to the game's animation.
constexpr ULONGLONG kShowDelayMs = 200;
constexpr ULONGLONG kHoldMs = 400;   // how long the last seen selection stands while the game's bar moves between rows
constexpr ULONGLONG kForceMs = 10000;   // the game is ended if it has not closed this long after "yes"
constexpr ULONGLONG kHookGraceMs = 1500;   // with the pause hooks in, the list is noted while the game builds it; the search waits for that first

ULONGLONG g_openedAt, g_closeAt, g_selSeen;
int g_sel = -1;   // the game's selected row, when last seen
bool g_dialog;
bool g_asked;   // the language was read for this opening of the menu
bool g_explained;   // the log said why the list was not on screen, for this opening of the menu
bool g_searched;    // the fallback search was started for this opening of the menu
ULONGLONG g_searchAt;   // when it may start: the hooks get a moment to note the list the game is building
bool g_shownLogged;   // how long the row took to appear was logged for this opening of the menu
bool g_dimmed;   // the game's selected row is drawn plain, because ours is the lit one
int g_focus = -1;   // the game's row the selection came from when one of our rows took it (first or last); -1 when none of ours is selected
int g_ours = -1;    // which of ours is selected: 0 Mods, 1 Exit
struct Keys { bool south, east, enter, back, click; int dir; } g_prev;

Keys readKeys() {
    auto key = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    int dir = pad::direction();
    if (key(VK_UP) || key('W')) dir = -1;
    else if (!dir && (key(VK_DOWN) || key('S'))) dir = 1;
    return {pad::down(pad::Button::South), pad::down(pad::Button::East), key(VK_RETURN), key(VK_ESCAPE) || key(VK_BACK),
            key(VK_LBUTTON), dir};
}

// The rows can be the game's own: copies of its Settings row that it lays out and draws, which makes them follow the screen as its own
// rows do. When the game's functions are not the expected ones the rows are drawn over the game instead (shared/pausehook.cpp).
bool g_native, g_nativeTried;
std::atomic<int> g_activate{-1};   // 0 Mods, 1 Exit: the row Accept was pressed on, read by the loop
std::atomic<bool> g_viseLinked{false};   // a VISE shim plugin took over the pause rows

bool viseLinked() { return g_viseLinked.load(); }

// Runs on the game's thread for each press of Accept. On one of our rows it is ours, and the game never sees it.
bool acceptOnOurRow() {
    int row = pausehook::ownRow(pausemenu::selectedRow());
    if (row < 0) return false;
    g_activate = row;
    return true;
}

// Sets the rows' words for the game's language; the labels read them when the pause menu is built.
void nativeTexts(const strings::Text& text) {
    static const strings::Text* shown;
    if (shown == &text) return;
    bool changed = shown != nullptr;
    shown = &text;
    texthook::set(0, L"Mods");
    texthook::set(1, text.row);
    if (changed && pausemenu::alive()) pausehook::refreshLabels();   // the menu is up in the old language: its rows ask again
}

void nativeSetup(const Context& c) {
    if (!game::base()) return;   // the game is not known yet: tried again on the next tick
    g_nativeTried = true;
    if (viseLinked()) {   // the VISE shim registers the rows itself; ours stay out of the game's list
        g_native = true;
        pausehook::install();   // the list is still noted as it is built; the shim's rows get their icons there
        if (texthook::install()) nativeTexts(strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str()));
        log("exit-game: the pause rows are VISE's");
        return;
    }
    if (!pausehook::install() || !texthook::install()) return;
    nativeTexts(strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str()));
    const pausehook::Row rows[2] = {{texthook::hash(0), 1}, {texthook::hash(1), 2}};
    g_native = pausehook::addRows(rows, 2);
    if (g_native) pausehook::onAccept(&acceptOnOurRow);
    log("exit-game: the pause rows are %s", g_native ? "the game's own" : "drawn over the game");
}

bool init() {
    if (overlay::init() && question::init()) return true;
    log("exit-game: the overlay windows could not be created");
    return false;
}

void reset() {
    overlay::listHide();
    question::close();
    inputblock::release();
    g_openedAt = 0;
    g_dialog = false;
    g_focus = -1;
    g_ours = -1;
    g_dimmed = false;   // the game's widgets are gone or about to be, so nothing is given back
    g_sel = -1;
    g_selSeen = 0;
    g_asked = false;
    g_explained = false;
    g_searched = false;
    g_shownLogged = false;
}

// The game's row gets its selected look back, before anything moves the game's selection.
void undim() {
    if (!g_dimmed) return;
    pausemenu::restore();
    g_dimmed = false;
}

// The game left its main pause list (a submenu is up): nothing of ours stays on screen or holds the game's input.
void away() {
    undim();
    overlay::listHide();
    inputblock::release();
    g_focus = -1;
    g_ours = -1;
    g_sel = -1;
    g_selSeen = 0;
}

// Our rows stop being the selected ones. `toGame` lets the key that did it reach the game, which then moves its own
// selection (it is still on the row we took it from); otherwise the game already is where the key leads.
void leave(bool toGame) {
    g_focus = -1;
    g_ours = -1;
    // Going on to another row, the game moves its own selection: it keeps the row we came from plain and lights the next one,
    // so nothing is given back. Going back to the row we came from, the game's selection is already there and is lit again.
    if (toGame) g_dimmed = false; else undim();
    if (toGame) inputblock::release();
    else inputblock::set(false);   // the held key stays hidden from the game until it is let go
}

// The question is up: its answer closes the game or goes back to the menu. The game sees none of this input meanwhile
// (shared/inputblock.cpp), so back does not close its pause menu.
void askTick(const Context& c) {
    if (g_closeAt) return;
    question::Answer answer = question::poll(c.window, c.device);
    if (answer == question::Answer::Yes) {
        log("exit-game: confirmed, closing the game window");
        PostMessageW(c.window, WM_CLOSE, 0, 0);
        g_closeAt = c.now + kForceMs;
    } else if (answer == question::Answer::No) {
        g_dialog = false;
        question::close();
        if (g_focus >= 0) inputblock::set(true);   // our row is still the selected one
    }
}

void openQuestion(const strings::Text& text) {
    g_dialog = true;
    question::open({text.title, text.body, text.yes, text.no});
    log("exit-game: pad check (PlayStation: %s):%s", pad::playStation() ? "yes" : "no", pad::describe().c_str());
}

// With the game's own rows, the game moves the selection among all eight and draws them; this only answers an Accept on ours.
void tickNative(const Context& c) {
    if (mods_menu::isOpen()) return;   // the Mods page has the screen and the input
    if (!g_openedAt) g_openedAt = c.now;
    // The language is read once per opening of the menu; if the game's text was not there yet, again a moment later.
    static ULONGLONG retryAt;
    if (!g_asked) { g_asked = true; retryAt = c.now + 1000; gamelang::start(); }
    else if (gamelang::failed() && c.now >= retryAt) { retryAt = c.now + 1000; gamelang::start(); }
    const strings::Text& text = strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str());
    int row = g_activate.exchange(-1);
    if (g_dialog) {
        askTick(c);
    } else if (row == 0) {
        mods_menu::open();
    } else if (row == 1) {
        openQuestion(text);
    }
}

void tick(const Context& c) {
    gamelang::fromText(texthook::settingsText());   // the game's own word for Settings, as the menu was drawn
    if (g_closeAt && c.now > g_closeAt) {
        log("exit-game: the game did not close, ending the process");
        ExitProcess(0);
    }
    if (!g_nativeTried) nativeSetup(c);   // once the game is known, long before its pause menu is first built
    if (!g_native) pausehook::install();
    Keys k = readKeys();
    Keys was = g_prev;
    g_prev = k;
    if (g_native) nativeTexts(strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str()));
    if (!(c.pauseMenuOpen && c.focused)) {
        if (g_openedAt) reset();
        return;
    }
    inputblock::install();
    if (g_native) { tickNative(c); return; }
    if (mods_menu::isOpen()) { overlay::listHide(); return; }   // the Mods page has the screen and the input; the keys are tracked above
    if (!g_openedAt) {
        g_openedAt = c.now;
    }
    // Whether the game's main pause list is up is read from its memory, a few reads. In a submenu (Game, Audio...) it is not,
    // and then nothing of ours is drawn or selected, and the game keeps its input. The question stays up once opened.
    if (!pausemenu::listVisible() && !g_dialog) {
        away();
        // The game builds the list again each time the menu opens. If the one we knew is gone, look for the new one (on a worker
        // thread: the loop never waits for it). A list that only is hidden, as in a submenu, is not looked for again.
        if (!g_explained && c.now - g_openedAt > 300 && !pausemenu::alive()) {
            g_explained = true;
            pausemenu::explain();
            g_searchAt = c.now + (pausehook::installed() ? kHookGraceMs : 0);
        }
        // The direct lookup is tried on every tick above; the search only runs once the hooks had their moment (or at once
        // when they are not there to note the list).
        if (g_explained && !g_searched && c.now >= g_searchAt && !pausemenu::alive()) {
            g_searched = true;
            pausemenu::search();
        }
        return;
    }
    static ULONGLONG nextReport;
    if (g_dialog && c.now >= nextReport) { nextReport = c.now + 1000; inputblock::report(); }
    ULONGLONG shown = c.now - g_openedAt;
    if (shown < kShowDelayMs) return;
    if (!g_asked) { g_asked = true; gamelang::start(); }   // the language is read from the game once per opening of the menu

    const strings::Text& text = strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str());
    bool pressed = k.dir != was.dir;   // a new direction (an edge)

    if (g_focus < 0 && !g_dialog) {
        // The game wraps from its last entry to its first and back. At either end it is kept from seeing the key that
        // would wrap, and the selection goes to our row instead.
        int sel = g_dimmed ? g_sel : selection::selectedRow(c.window);   // the game's bar is off while ours is lit
        if (sel >= 0) { g_sel = sel; g_selSeen = c.now; }
        const int last = selection::kRows - 1;
        if (c.now - g_selSeen >= kHoldMs) {   // no selected row on screen: a submenu, so the game's screen is left alone
            overlay::listHide();
            inputblock::maskMove(false, false);
            return;
        }
        inputblock::maskMove(sel == 0, sel == last);
        if ((sel == last && pressed && k.dir == 1) || (sel == 0 && pressed && k.dir == -1)) {
            g_focus = sel;
            g_ours = sel == 0 ? 1 : 0;   // down past the last row lands on Mods, the first on top of Exit
            inputblock::set(true);
            inputblock::maskMove(false, false);
        }
    } else if (g_focus >= 0 && !g_dialog) {
        bool fromTop = g_focus == 0;
        // Up from Mods goes to the game's last entry (the game wraps from its first); down from Exit goes to its first (the game wraps from
        // its last). Between our two rows the selection only moves here.
        if (pressed && k.dir == -1) { if (g_ours > 0) g_ours--; else leave(fromTop); }
        else if (pressed && k.dir == 1) { if (g_ours < 1) g_ours++; else leave(!fromTop); }
        else if ((k.east && !was.east) || (k.back && !was.back)) { undim(); leave(true); }   // back closes the game's pause menu as usual
    }
    // The mouse is polled, because the list takes no clicks of its own: our row lights up under the pointer.
    POINT cursor;
    int hovered = c.device == Device::KeyboardMouse && GetCursorPos(&cursor) ? overlay::rowAt(c.window, cursor) : -1;
    bool hover = hovered >= 0;
    bool rowPressed = hover && k.click && !was.click;
    if (!g_dialog) {
        bool confirm = g_focus >= 0 && ((k.south && !was.south) || (k.enter && !was.enter));
        int row = rowPressed ? hovered : confirm ? g_ours : -1;
        if (row == 0) {
            mods_menu::open();
            return;
        }
        if (row == 1) openQuestion(text);
    } else {
        askTick(c);
    }
    int lit = g_dialog ? 1 : g_focus >= 0 ? g_ours : hovered;   // which of ours is lit, -1 for none
    if (lit >= 0 && !g_dimmed) {
        int row = g_focus >= 0 ? g_focus : g_sel;
        if (row >= 0 && pausemenu::deselect(row)) g_dimmed = true;
    } else if (lit < 0) {
        undim();
    }
    overlay::listShow(c.window, text, lit);
    if (!g_shownLogged) { g_shownLogged = true; log("exit-game: the row is up %llu ms after the menu opened", shown); }
}
}  // namespace

// Called by the VISE shim plugin (plugins/*.asi) once it has registered our pause rows through the host API; the
// entry handle ids let the row widgets be found for their icons (a row's text label is id + an offset in pausehook).
extern "C" {
__declspec(dllexport) void vp_vise_shim_link(uint32_t modsId, uint32_t exitId) {
    g_viseLinked = true;
    pausehook::viseRows(modsId, exitId);
}

// Called by the shim when one of its pause entries is selected: 0 Mods, 1 Exit.
__declspec(dllexport) void vp_vise_activate(int row) {
    if (row >= 0 && row <= 1) g_activate = row;
}
}  // extern "C"

const Feature feature = {"exit-game", init, tick};
}  // namespace vp::exit_game
