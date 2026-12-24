#include "mods_menu.h"
#include <algorithm>
#include <functional>
#include "features/filters/filters.h"
#include "features/game-options/game_options.h"
#include "page.h"
#include "shared/gamelang.h"
#include "shared/inputblock.h"
#include "shared/log.h"
#include "shared/pad.h"
#include "shared/settings.h"
#include "shared/ui.h"
#include "strings.h"

namespace vp::mods_menu {
namespace {
using page::Item;
using page::Kind;
constexpr int kSteps = 10;   // a filter's slider goes from 0 (the filter off) to 10 (the game's own)
constexpr ULONGLONG kRepeatDelayMs = 400, kRepeatMs = 90;
constexpr wchar_t kPreviewSwitch[] = L"vicepatch-preview.on";
constexpr wchar_t kSection[] = L"Vice Patch";   // the mod's own section of hexabyss-update.ini, where the filters are kept too

// One setting of a mod's page: what the page draws, the note shown for it, the value it goes back to, and what changes it.
struct Row {
    Item item;
    std::wstring note;
    std::vector<std::wstring> options;   // a choice's option names
    int def = 0;
    std::function<void(int)> set;
};
struct Tab { std::wstring name; std::vector<Row> rows; };

bool g_open;
int g_tab, g_selected;
ui::Keys g_was;
bool g_wasQ, g_wasE;
int g_sideHeld;   // the direction a left or right key is held in
ULONGLONG g_sideSince, g_sideNext;

// The preview tab shows every kind of row the page can draw, with state of its own that is not saved. It exists only while a file
// called vicepatch-preview.on is in the mods folder, to look at the page's controls (see README.md).
struct Demo { int slider = 4, toggle = 0, choice = 1, radio = 0, extra = 0; } g_demo;

// Whether the update check runs when the game starts (updates= in the mod's section of hexabyss-update.ini). Read when the page opens and
// kept here after that, because the page is built again on every tick.
int g_updates = 1;

bool previewOn() {
    static int on = -1;
    if (on < 0) on = GetFileAttributesW((logDirectory() + kPreviewSwitch).c_str()) != INVALID_FILE_ATTRIBUTES;
    return on;
}

Row slider(const std::wstring& name, const std::wstring& note, int value, int def, std::function<void(int)> set, bool enabled = true) {
    Row r;
    r.item = {Kind::Slider, name, L"", value, kSteps, enabled};
    r.note = note; r.def = def; r.set = std::move(set);
    return r;
}

Row heading(const std::wstring& name) { Row r; r.item.kind = Kind::Heading; r.item.name = name; return r; }

std::vector<Tab> build(const strings::Text& t) {
    std::vector<Tab> tabs;
    Tab filtersTab{L"Vice Patch", {}};
    filtersTab.rows.push_back(heading(t.section));
    for (int i = 0; i < filters::Count; i++) {
        filters::Id id = (filters::Id)i;
        filtersTab.rows.push_back(slider(t.names[i], std::wstring(t.notes[i]) + L"\n\n" + t.scale, filters::kept(id) / 10, kSteps,
                                         [id](int v) { filters::setKept(id, v * 10); }));
    }
    filtersTab.rows.push_back(heading(L"Game Options"));
    Row autosave;
    for (int i = 0; i <= game_options::kLastChoice; ++i) autosave.options.push_back(game_options::label(i));
    int current = game_options::choice();
    autosave.item = {Kind::Choice, L"Autosave", autosave.options[current], current, (int)autosave.options.size(), true};
    autosave.item.compactChoice = true;
    autosave.note = L"Autosave interval. Pause-menu time counts. A due save waits for gameplay to resume. Default is 15 minutes.";
    autosave.def = game_options::kDefaultChoice;
    autosave.set = [](int v) { game_options::setChoice(v); };
    filtersTab.rows.push_back(std::move(autosave));
    filtersTab.rows.push_back(heading(t.updates));
    Row check; check.item = {Kind::Toggle, t.updatesName, g_updates ? t.yes : t.no, g_updates, 1, true};
    check.note = t.updatesNote; check.def = 1;
    check.set = [](int v) { g_updates = v; settings::setInt(kSection, settings::kUpdatesKey, v); };
    filtersTab.rows.push_back(check);
    tabs.push_back(std::move(filtersTab));
    if (previewOn()) {
        Tab demo{L"Preview", {}};
        demo.rows.push_back(heading(L"Controls"));
        demo.rows.push_back(slider(L"Slider", L"A value from 0 to 10, changed with left and right.", g_demo.slider, 4, [](int v) { g_demo.slider = v; }));
        Row sw; sw.item = {Kind::Toggle, L"Switch", g_demo.toggle ? t.yes : t.no, g_demo.toggle, 1, true};
        sw.note = L"On or off. Confirm flips it; left is off and right is on."; sw.def = 0; sw.set = [](int v) { g_demo.toggle = v; };
        demo.rows.push_back(sw);
        Row ch; ch.options = {L"Default", L"Fast", L"Slow", L"Custom"};
        ch.item = {Kind::Choice, L"Choice", ch.options[g_demo.choice], g_demo.choice, (int)ch.options.size(), true};
        ch.note = L"One of a few options. Left and right go through them and wrap; confirm goes to the next."; ch.def = 0; ch.set = [](int v) { g_demo.choice = v; };
        demo.rows.push_back(ch);
        demo.rows.push_back(heading(L"Radio"));
        for (int i = 0; i < 2; i++) {
            Row rd; rd.item = {Kind::Radio, i ? L"Second option" : L"First option", L"", g_demo.radio == i, 1, true};
            rd.note = L"Only one of the group is chosen. Confirm chooses this one."; rd.def = 0; rd.set = [i](int) { g_demo.radio = i; };
            demo.rows.push_back(rd);
        }
        demo.rows.push_back(heading(L"Faint"));
        demo.rows.push_back(slider(L"A row that cannot be used", L"A disabled row is faint and is skipped by the selection.", 3, 3, [](int) {}, false));
        demo.rows.push_back(heading(L"Scrolling"));
        for (int i = 0; i < 8; i++)
            demo.rows.push_back(slider(L"Another slider " + std::to_wstring(i + 1), L"Enough rows to make the list scroll.", i, 0, [](int) {}));
        tabs.push_back(std::move(demo));
    }
    return tabs;
}

bool selectable(const Row& r) { return r.item.kind != Kind::Heading && r.item.enabled; }

int firstSelectable(const Tab& tab) {
    for (size_t i = 0; i < tab.rows.size(); i++) if (selectable(tab.rows[i])) return (int)i;
    return 0;
}

int move(const Tab& tab, int from, int dir) {   // the next row that can be selected, wrapping
    int n = (int)tab.rows.size();
    for (int i = 1; i <= n; i++) {
        int at = ((from + dir * i) % n + n) % n;
        if (selectable(tab.rows[at])) return at;
    }
    return from;
}

void adjust(Row& r, int dir) {   // left and right
    const Item& it = r.item;
    if (it.kind == Kind::Slider) r.set(std::clamp(it.value + dir, 0, it.max));
    else if (it.kind == Kind::Choice) r.set(((it.value + dir) % it.max + it.max) % it.max);
    else if (it.kind == Kind::Toggle) r.set(dir > 0 ? 1 : 0);
}

void activate(Row& r) {   // confirm
    const Item& it = r.item;
    if (it.kind == Kind::Toggle) r.set(1 - it.value);
    else if (it.kind == Kind::Choice) r.set((it.value + 1) % it.max);
    else if (it.kind == Kind::Radio) r.set(1);
}

int sideways() {   // the keys and the D-pad that change a value
    auto key = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    if (key(VK_LEFT) || key('A')) return -1;
    if (key(VK_RIGHT) || key('D')) return 1;
    return pad::sideways();
}

void close() {
    if (!g_open) return;
    g_open = false;
    page::hide();
    inputblock::hold(false);
    log("mods-menu: closed");
}

bool init() { return page::init(); }

void tick(const Context& c) {
    if (!g_open) return;
    if (!c.pauseMenuOpen || !c.focused) { close(); return; }
    const strings::Text& t = strings::get(gamelang::detected() ? gamelang::detected() : c.locale.c_str());
    std::vector<Tab> tabs = build(t);
    g_tab = std::clamp(g_tab, 0, (int)tabs.size() - 1);
    Tab* tab = &tabs[g_tab];
    auto switchTab = [&](int to) {
        g_tab = ((to % (int)tabs.size()) + (int)tabs.size()) % (int)tabs.size();
        tab = &tabs[g_tab];
        g_selected = firstSelectable(*tab);
    };
    if (g_selected < 0) g_selected = firstSelectable(*tab);
    g_selected = std::clamp(g_selected, 0, (int)tab->rows.size() - 1);

    ui::Keys k = ui::readKeys(), was = g_was;
    g_was = k;
    auto key = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    bool q = key('Q') || pad::down(pad::Button::LeftShoulder), e = key('E') || pad::down(pad::Button::RightShoulder);
    bool wasQ = g_wasQ, wasE = g_wasE;
    g_wasQ = q; g_wasE = e;

    if ((k.east && !was.east) || (k.back && !was.back)) { close(); return; }
    if (k.dir != was.dir && k.dir != 0) g_selected = move(*tab, g_selected, k.dir);   // the list wraps, as the game's do
    if (q && !wasQ) switchTab(g_tab - 1);
    if (e && !wasE) switchTab(g_tab + 1);
    Row& row = tab->rows[g_selected];
    if (selectable(row)) {
        if ((k.south && !was.south) || (k.enter && !was.enter)) activate(row);
        if ((k.west && !was.west) || (k.extra && !was.extra)) row.set(row.def);   // put the selected one back to its default
    }

    int side = sideways();
    if (side != g_sideHeld) { g_sideHeld = side; g_sideSince = g_sideNext = c.now; }
    if (side != 0 && c.now >= g_sideNext && selectable(row)) {
        adjust(row, side);
        g_sideNext = c.now + (g_sideNext == g_sideSince ? kRepeatDelayMs : kRepeatMs);
    }

    int index, value;
    switch (page::click(index, value)) {
    case page::Click::Back: close(); return;
    case page::Click::Restore: if (selectable(row)) row.set(row.def); break;
    case page::Click::Tab: switchTab(index); break;
    case page::Click::Row: g_selected = index; break;
    case page::Click::Slider:
        g_selected = index;
        tab->rows[index].set(std::clamp((int)std::lround(value / 1000.0 * tab->rows[index].item.max), 0, tab->rows[index].item.max));
        break;
    case page::Click::Step:
        g_selected = index;
        if (value == 0) activate(tab->rows[index]); else adjust(tab->rows[index], value);
        break;
    default: break;
    }

    // What the page shows is built again, with the values as they are after the input above.
    tabs = build(t);
    tab = &tabs[g_tab];
    page::View v;
    v.title = L"Mods";
    for (const Tab& tb : tabs) v.tabs.push_back(tb.name);
    v.tab = g_tab;
    for (const Row& r : tab->rows) v.items.push_back(r.item);
    v.selected = g_selected;
    v.detailTitle = tab->rows[g_selected].item.name;
    v.detailText = tab->rows[g_selected].note;
    v.restore = t.restore;
    v.back = t.back;
    page::show(c.window, v, c.device);
}
}  // namespace

void open() {
    if (g_open) return;
    g_open = true;
    g_tab = 0;
    // Keys held now (the one that opened the page) do not count until they are let go.
    g_was = ui::readKeys();
    g_wasQ = g_wasE = true;
    g_sideHeld = sideways();
    g_sideNext = g_sideHeld ? ~0ULL : 0;
    g_sideSince = 0;
    g_selected = -1;   // the first setting is picked on the first tick
    g_updates = settings::getInt(kSection, settings::kUpdatesKey, 1, 0, 1);
    inputblock::install(true);
    inputblock::hold(true);
    gamelang::start();
    log("mods-menu: opened");
}

bool isOpen() { return g_open; }

const Feature feature = {"mods-menu", init, tick};
}  // namespace vp::mods_menu
