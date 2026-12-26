// The rows added to the pause list, with other mods adding rows too (src/shared/pausehook.cpp). The game's layout source and its widgets
// are made of plain memory here, laid out as the code reads them, and the game's own functions (copy, link, find an attribute) are small
// stand-ins. Nothing needs the game.
#include "../src/shared/pausehook.cpp"
#include "../src/shared/texthook.cpp"   // for the stand-in of the game's text lookup
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); g_failed++; } } while (0)
static int g_failed;

using namespace vp::pausehook;

namespace {
constexpr size_t kPanelMark = 0xF0;   // a byte of the stand-in nodes: 1 for a widget that holds children
constexpr size_t kSourceLabel = 0x100;   // the label a source row carries, copied into its widget's text
constexpr uint32_t kMods = 0x56504D00, kExit = 0x56504D01, kForeign = 0x41000041;

template <class T> T& at(void* n, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(n) + off); }
void* mk() { return calloc(1, 0x400); }

// ---- the layout source ----
void addChild(void* parent, void* c) {
    at<void*>(c, kSourceParent) = parent;
    void** slot = &at<void*>(parent, kSourceFirst);
    while (*slot) slot = &at<void*>(*slot, kSourceNext);
    *slot = c;
}
void* nameAttr(void* row, const char* text) {
    void* c = mk();
    at<const char*>(c, 0) = "Name";
    at<uint8_t>(c, 0x1a) = 0x20;
    char* buf = static_cast<char*>(calloc(1, 64));
    strcpy(buf, text);
    at<char*>(c, 0x50) = buf;
    at<uint32_t>(c, 0x58) = static_cast<uint32_t>(strlen(text) + 1);
    at<uint32_t>(c, 0x5c) = 64;
    addChild(row, c);
    return c;
}
void* sourceRow(const char* name, uint32_t label) {
    void* r = mk();
    nameAttr(r, name);
    at<uint32_t>(r, kSourceLabel) = label;
    return r;
}
void* stackNode() {
    void* s = mk();
    void* type = mk();
    at<const char*>(type, 0) = "type";
    at<uint8_t>(type, 0x10) = 0;
    at<const char*>(type, 8) = "rage__fwuiStackPanel";
    addChild(s, type);
    return s;
}
const char* nameText(void* row) {
    for (void* c = at<void*>(row, kSourceFirst); c; c = at<void*>(c, kSourceNext))
        if (at<const char*>(c, 0) && !strcmp(at<const char*>(c, 0), "Name")) return at<char*>(c, 0x50);
    return "";
}
// The pause list's source as the game ships it: six rows and the hidden stack panel, inside a stack panel of its own.
void* gameSource(const char* settingsName = "PREFAB_List_Item_Settings") {
    const char* names[6] = {"pm_map_000", "pm_game_00", "pm_store_0", "pm_help_00", "pm_photo_0", settingsName};
    void* holder = stackNode();
    void* element = mk();
    addChild(holder, element);
    for (int i = 0; i < 6; i++) addChild(element, sourceRow(names[i], i == 5 ? kSettingsLabel : 0x1000u + i));
    addChild(element, stackNode());
    return element;
}
int rowsOf(void* element) {
    int n = 0;
    for (void* c = at<void*>(element, kSourceFirst); c; c = at<void*>(c, kSourceNext)) n++;
    return n;
}
void* sourceAt(void* element, int i) { return childAt(element, i); }

// ---- stand-ins for the game's functions ----
void* standInPanel(void* n) { return at<uint8_t>(n, kPanelMark) == 1 ? n : nullptr; }
void* standInAttr(void* node, const char* name) {
    for (void* c = at<void*>(node, kSourceFirst); c; c = at<void*>(c, kSourceNext))
        if (at<const char*>(c, 0) && !strcmp(at<const char*>(c, 0), name)) return c;
    return nullptr;
}
void* standInCopy(void* source) {
    void* r = mk();
    memcpy(r, source, 0x400);
    at<void*>(r, kSourceFirst) = nullptr;
    at<void*>(r, kSourceNext) = nullptr;
    at<void*>(r, kSourceParent) = nullptr;
    for (void* c = at<void*>(source, kSourceFirst); c; c = at<void*>(c, kSourceNext)) {
        void* nc = mk();
        memcpy(nc, c, 0x400);
        at<void*>(nc, kSourceFirst) = nullptr;
        at<void*>(nc, kSourceNext) = nullptr;
        if (at<const char*>(c, 0) && !strcmp(at<const char*>(c, 0), "Name")) {   // the copy owns its name
            char* buf = static_cast<char*>(calloc(1, 64));
            strcpy(buf, at<char*>(c, 0x50));
            at<char*>(nc, 0x50) = buf;
        }
        addChild(r, nc);
    }
    return r;
}
void standInInsert(void* copy, void* previous) {
    at<void*>(copy, kSourceNext) = at<void*>(previous, kSourceNext);
    at<void*>(previous, kSourceNext) = copy;
    at<void*>(copy, kSourceParent) = at<void*>(previous, kSourceParent);
}
int g_routed;
int standInRoute(void*, void*) { g_routed++; return 0; }
int g_parses;
void standInParse(void*, void*, void*) { g_parses++; }
void (*g_insideAttach)(void* list);   // what the hooks of other mods do while the game attaches the widgets
void* g_list_under_test;
void standInAttach(void*, void*, uint8_t) { if (g_insideAttach) g_insideAttach(g_list_under_test); }

// ---- the widgets ----
void* widgetRow(uint32_t label, bool settingsIcon) {
    void* row = mk();
    at<uintptr_t>(row, 0) = g_base + kRowVt;
    at<uint8_t>(row, kPanelMark) = 1;
    at<uint32_t>(row, kStyleFlags) = kHighlightLatch;
    void* icon = mk();
    at<uintptr_t>(icon, 0) = g_base + kIconVt;
    at<uint64_t>(icon, kTextureSetOffset) = kPauseIconSet;
    at<uint32_t>(icon, kTextureHashOffset) = settingsIcon ? kFromSettings.plain : 0x77;
    void* text = mk();
    at<uintptr_t>(text, 0) = g_base + kTextVt;
    at<uint32_t>(text, kLabelOffset) = label;
    at<uint64_t>(text, kResolvedOffset) = 0xABCD;
    void** kids = static_cast<void**>(calloc(2, sizeof(void*)));
    kids[0] = icon;
    kids[1] = text;
    at<uint32_t>(row, kChildCount) = 2;
    at<void**>(row, kChildArray) = kids;
    return row;
}
std::vector<void*> g_widgets;   // the list's children, in order
void publish(void* list) {
    void** arr = static_cast<void**>(calloc(g_widgets.size() + 1, sizeof(void*)));
    for (size_t i = 0; i < g_widgets.size(); i++) arr[i] = g_widgets[i];
    at<uint32_t>(list, kChildCount) = static_cast<uint32_t>(g_widgets.size());
    at<void**>(list, kChildArray) = arr;
}
// What the game builds from the source: a row for each child but the last, then a hidden panel.
void* buildList(void* element) {
    void* list = mk();
    at<uint8_t>(list, kPanelMark) = 1;
    g_widgets.clear();
    int n = rowsOf(element);
    for (int i = 0; i < n - 1; i++) {
        void* src = sourceAt(element, i);
        g_widgets.push_back(widgetRow(at<uint32_t>(src, kSourceLabel), at<uint32_t>(src, kSourceLabel) == kSettingsLabel));
    }
    void* hidden = mk();
    at<uint8_t>(hidden, kPanelMark) = 0;
    g_widgets.push_back(hidden);
    publish(list);
    return list;
}
uint32_t labelOf(void* row) { return at<uint32_t>(at<void**>(row, kChildArray)[1], kLabelOffset); }
uint32_t iconOf(void* row) { return at<uint32_t>(at<void**>(row, kChildArray)[0], kTextureHashOffset); }
uint64_t resolvedOf(void* row) { return at<uint64_t>(at<void**>(row, kChildArray)[1], kResolvedOffset); }

// A mod made on its own: a copy of the Settings row linked after Settings and named "~1", written by hand as such a mod would.
void foreignSourceRow(void* element, uint32_t label) {
    void* settings = sourceAt(element, 5);
    void* copy = standInCopy(settings);
    char* name = at<char*>(at<void*>(copy, kSourceFirst), 0x50);
    uint32_t size = at<uint32_t>(at<void*>(copy, kSourceFirst), 0x58);
    name[size - 3] = '~';
    name[size - 2] = '1';
    standInInsert(copy, settings);
    at<uint32_t>(copy, kSourceLabel) = kSettingsLabel;   // it starts as a Settings row; the mod gives it its text at the widgets
    (void)label;
}
void foreignRelabelsSeventh(void* list) {   // the same mod, at the widgets: "the seventh row is mine"
    uint32_t count = at<uint32_t>(list, kChildCount);
    void** kids = at<void**>(list, kChildArray);
    if (count > 6) {
        void* text = at<void**>(kids[6], kChildArray)[1];
        at<uint32_t>(text, kLabelOffset) = kForeign;
    }
}
void foreignAddsWidgetBeforeSettings(void* list) {   // a mod that adds its widget straight to the list, ahead of Settings
    g_widgets.insert(g_widgets.begin() + 5, widgetRow(0x55550001, false));
    publish(list);
}
void foreignBoth(void* list) {
    foreignAddsWidgetBeforeSettings(list);
    foreignRelabelsSeventh(list);
}

void reset() {
    g_base = 0x140000000ull;
    g_ok = true;
    g_rowsOn = true;
    g_rowCount = 2;
    g_rows[0] = {kMods, 1};
    g_rows[1] = {kExit, 2};
    g_isPanel = standInPanel;
    g_findAttr = standInAttr;
    g_copy = standInCopy;
    g_insert = standInInsert;
    g_route = standInRoute;
    g_parse = standInParse;
    g_parses = 0;
    g_attach = standInAttach;
    g_insideAttach = nullptr;
    g_looking = 0;
    g_list = 0;
    g_doneAt = 0;
    for (void*& d : g_done) d = nullptr;
}

// One opening of the pause menu: the game parses the source (twice), builds the widgets, and attaches them.
void* openMenu(void* element, void (*beforeScan)(void*), void (*duringAttach)(void*)) {
    parseDetour(nullptr, element, nullptr);
    parseDetour(nullptr, element, nullptr);
    void* list = buildList(element);
    g_list_under_test = list;
    void* root = mk();
    at<uint8_t>(root, kPanelMark) = 1;
    void** kids = static_cast<void**>(calloc(1, sizeof(void*)));
    kids[0] = list;
    at<uint32_t>(root, kChildCount) = 1;
    at<void**>(root, kChildArray) = kids;
    if (beforeScan) beforeScan(list);
    g_insideAttach = duringAttach;
    attachDetour(nullptr, root, 0);
    return list;
}

int places(int slot) {   // where the list holds the row with this label's slot, -1 if none
    int found = -1;
    for (size_t i = 0; i < g_widgets.size(); i++)
        if (isRow(g_widgets[i]) && labelOf(g_widgets[i]) == g_rows[slot].label) found = static_cast<int>(i);
    return found;
}

void alone() {
    reset();
    void* element = gameSource();
    void* list = openMenu(element, nullptr, nullptr);
    (void)list;
    CHECK(rowsOf(element) == 9);                     // six, ours two, the hidden stack
    CHECK(sourceAt(element, 6) != nullptr && at<uint32_t>(sourceAt(element, 6), kSourceLabel) == kSettingsLabel);
    CHECK(places(0) == 6 && places(1) == 7);         // at the end of the list
    CHECK(labelOf(g_widgets[5]) == kSettingsLabel);  // the game's own Settings row is left alone
    CHECK(iconOf(g_widgets[6]) == kIcon[1].plain && iconOf(g_widgets[7]) == kIcon[2].plain);
    CHECK(iconOf(g_widgets[5]) == kFromSettings.plain);
    CHECK(at<uint32_t>(g_widgets[6], kStyleFlags) == 0 && at<uint32_t>(g_widgets[5], kStyleFlags) == kHighlightLatch);
    CHECK(strcmp(nameText(sourceAt(element, 6)), nameText(sourceAt(element, 7))) != 0);
    CHECK(strcmp(nameText(sourceAt(element, 6)), nameText(sourceAt(element, 5))) != 0);
    for (int i = 0; i < 9; i++) CHECK(ownRow(i) == (i == 6 ? 0 : i == 7 ? 1 : -1));
    CHECK(ownRow(-1) == -1 && ownRow(500) == -1);
}

void threeModsAddRowsNextToSettings() {
    reset();
    void* element = gameSource();
    for (int i = 0; i < 3; i++) foreignSourceRow(element, 0);   // three mods, all "~1", all after Settings
    void* list = openMenu(element, nullptr, foreignRelabelsSeventh);   // and each of them relabels the seventh widget
    (void)list;
    CHECK(rowsOf(element) == 12);
    CHECK(places(0) == 9 && places(1) == 10);
    for (int i = 0; i < 12; i++) CHECK(ownRow(i) == (i == 9 ? 0 : i == 10 ? 1 : -1));
    CHECK(labelOf(g_widgets[6]) == kForeign);                    // theirs, left as they put it
    CHECK(labelOf(g_widgets[7]) == kSettingsLabel && labelOf(g_widgets[8]) == kSettingsLabel);   // theirs, never given our text
    // every name of the list is different from ours, and ours from each other
    std::string a = nameText(sourceAt(element, 9)), b = nameText(sourceAt(element, 10));
    CHECK(a != b);
    for (int i = 0; i < 9; i++) CHECK(a != nameText(sourceAt(element, i)) && b != nameText(sourceAt(element, i)));
    CHECK(a.back() != '1' && b.back() != '1');
}

void widgetAddedAfterTheScanDoesNotShiftOurs() {
    reset();
    void* element = gameSource();
    openMenu(element, nullptr, foreignAddsWidgetBeforeSettings);   // added while attaching: the rows move down one place
    CHECK(places(0) == 7 && places(1) == 8);
    for (int i = 0; i < 10; i++) CHECK(ownRow(i) == (i == 7 ? 0 : i == 8 ? 1 : -1));
    CHECK(labelOf(g_widgets[5]) == 0x55550001 && labelOf(g_widgets[6]) == kSettingsLabel);
}

void widgetAddedBeforeTheScanStillFindsTheList() {
    reset();
    void* element = gameSource();
    openMenu(element, foreignAddsWidgetBeforeSettings, nullptr);   // Settings is no longer the sixth widget
    CHECK(g_list != 0);
    CHECK(places(0) == 7 && places(1) == 8);
    for (int i = 0; i < 10; i++) CHECK(ownRow(i) == (i == 7 ? 0 : i == 8 ? 1 : -1));
}

void everythingAtOnce() {
    reset();
    void* element = gameSource();
    foreignSourceRow(element, 0);
    foreignSourceRow(element, 0);
    openMenu(element, nullptr, foreignBoth);
    CHECK(places(0) == 9 && places(1) == 10);
    CHECK(ownRow(9) == 0 && ownRow(10) == 1);
    for (int i = 0; i < 9; i++) CHECK(ownRow(i) == -1);
}

void refreshOnlyTouchesOurRows() {
    reset();
    void* element = gameSource();
    foreignSourceRow(element, 0);
    openMenu(element, nullptr, foreignRelabelsSeventh);
    for (void* w : g_widgets) if (isRow(w)) at<uint64_t>(at<void**>(w, kChildArray)[1], kResolvedOffset) = 0xABCD;   // every text resolved
    refreshLabels();
    for (size_t i = 0; i < g_widgets.size(); i++) {
        if (!isRow(g_widgets[i])) continue;
        bool ours = static_cast<int>(i) == places(0) || static_cast<int>(i) == places(1);
        CHECK(resolvedOf(g_widgets[i]) == (ours ? 0 : 0xABCD));   // ours ask for their text again, the others keep theirs
    }
}

void nothingChangesWhenTheListIsNotThere() {
    reset();
    void* element = gameSource();
    void* list = openMenu(element, nullptr, nullptr);
    // a list whose Settings row is gone: the rows are not guessed
    reset();
    void* list2 = buildList(gameSource());
    for (void* w : g_widgets) if (isRow(w)) at<uint32_t>(at<void**>(w, kChildArray)[1], kLabelOffset) = 0x1234;
    customize(list2);
    for (void* w : g_widgets) if (isRow(w)) CHECK(labelOf(w) == 0x1234);
    // only one Settings-labelled row, so no row of ours among them
    reset();
    list2 = buildList(gameSource());
    for (void* w : g_widgets) if (isRow(w) && labelOf(w) != kSettingsLabel) at<uint32_t>(at<void**>(w, kChildArray)[1], kLabelOffset) = 0x1234;
    customize(list2);
    CHECK(labelOf(g_widgets[5]) == kSettingsLabel);
    (void)list;
    // and nothing is answered for a place before any list was found
    reset();
    CHECK(ownRow(6) == -1);
    g_rowsOn = false;
    CHECK(ownRow(6) == -1);
}

void sourceChecks() {
    reset();
    void* ok = gameSource();
    CHECK(isListSource(ok));
    void* five = gameSource();
    void* last = sourceAt(five, 6);
    at<void*>(sourceAt(five, 5), kSourceNext) = nullptr;   // six children only
    CHECK(!isListSource(five));
    (void)last;
    void* noStack = gameSource();
    void* stackAt = sourceAt(noStack, 6);
    at<void*>(stackAt, kSourceFirst) = nullptr;   // the last child has nothing in it
    CHECK(!isListSource(noStack));
    void* plainLast = gameSource();
    void* lastNode = sourceAt(plainLast, 6);
    at<const char*>(at<void*>(lastNode, kSourceFirst), 8) = "something_else";
    CHECK(!isListSource(plainLast));
    void* emptyRow = gameSource();
    at<void*>(sourceAt(emptyRow, 2), kSourceFirst) = nullptr;   // a row without children
    CHECK(!isListSource(emptyRow));
    void* many = gameSource();
    foreignSourceRow(many, 0);
    foreignSourceRow(many, 0);
    CHECK(isListSource(many));   // rows of other mods do not hide the list
}

// The shop's product panel has the same stack shape as a pause list extended by three mods.
// The two passes must both reach the game without adding copies or starting a pause widget search.
void shopLayoutStaysIntact() {
    reset();
    void* panel = stackNode();
    nameAttr(panel, "PRE_Product_Info_Panel");
    void* element = mk();
    addChild(panel, element);
    const char* counter = "GRD_Description_And_Counter_Container";
    for (int i = 0; i < 9; i++) addChild(element, sourceRow(i == 5 ? counter : "product_item", 0x300u + i));
    addChild(element, stackNode());
    void* original[10];
    for (int i = 0; i < 10; i++) original[i] = sourceAt(element, i);
    CHECK(!isListSource(element));
    for (int pass = 0; pass < 2; pass++) {
        parseDetour(nullptr, element, nullptr);
        CHECK(rowsOf(element) == 10);
        CHECK(g_doneAt == 0 && g_looking == 0);
    }
    CHECK(g_parses == 2);
    for (int i = 0; i < 10; i++) CHECK(sourceAt(element, i) == original[i]);
    CHECK(strcmp(nameText(original[5]), counter) == 0);
    CHECK(g_rowsOn && g_ok);
    openMenu(gameSource(), nullptr, nullptr);
    CHECK(places(0) == 6 && places(1) == 7);
}

void onlyTheSettingsSourceMatches() {
    reset();
    // Keep the label hash and shape of a real pause list. Only the source name differs.
    for (const char* name : {"GRD_Description_And_Counter_Container", "PREFAB_List_Item_SettingsExtra",
                             "PREFAB_List_Item_Settin~V", "other_row"}) {
        void* element = gameSource(name);
        parseDetour(nullptr, element, nullptr);
        CHECK(rowsOf(element) == 7 && g_doneAt == 0 && g_looking == 0);
    }
    void* element = gameSource();
    void* attr = at<void*>(sourceAt(element, 5), kSourceFirst);
    at<const char*>(attr, 0) = "Other";
    CHECK(!isListSource(element));
    at<const char*>(attr, 0) = "Name";
    at<uint32_t>(attr, 0x5c) = 1;   // invalid buffer
    CHECK(!isListSource(element));
    at<uint32_t>(attr, 0x5c) = 64;
    at<uint32_t>(attr, 0x58)++;     // extra trailing null in the source buffer
    CHECK(isListSource(element));
    void* holder = at<void*>(element, kSourceParent);
    at<const char*>(at<void*>(holder, kSourceFirst), 8) = "rage__fwuiGrid";
    CHECK(!isListSource(element));
    parseDetour(nullptr, element, nullptr);
    CHECK(g_doneAt == 0 && g_looking == 0);
}

void namesRunOut() {
    reset();
    void* element = gameSource();
    // other mods already use every letter this code would pick
    const char* letters = "VPXKQZJWHB";
    for (const char* l = letters; *l; l++) {
        void* settings = sourceAt(element, 5);
        void* copy = standInCopy(settings);
        char* name = at<char*>(at<void*>(copy, kSourceFirst), 0x50);
        uint32_t size = at<uint32_t>(at<void*>(copy, kSourceFirst), 0x58);
        name[size - 3] = '~';
        name[size - 2] = *l;
        standInInsert(copy, settings);
    }
    void* settings = sourceAt(element, 5);
    void* copy = standInCopy(settings);
    CHECK(!renameCopy(settings, copy, element));   // no free letter: it says so, and changes nothing
    CHECK(strcmp(nameText(copy), nameText(settings)) == 0);
    openMenu(element, nullptr, nullptr);               // and the menu still opens
}

void secondOpeningStartsAgain() {
    reset();
    void* element = gameSource();
    openMenu(element, nullptr, nullptr);
    // the game reads a new source each time the menu opens
    void* again = gameSource();
    foreignSourceRow(again, 0);
    openMenu(again, nullptr, foreignRelabelsSeventh);
    CHECK(places(0) == 7 && places(1) == 8 && ownRow(7) == 0 && ownRow(8) == 1);
}

// The extender's rows: their words are answered by its text lookup, and our icons are on them from the first opening.
struct Words { const void* const* vtable; const char* text; };
bool readWords(void* self, int, void* record) {
    memcpy(static_cast<uint8_t*>(record) + 0x18, &static_cast<Words*>(self)->text, sizeof(char*));
    return true;
}
const void* const kWordsVt[2] = {nullptr, reinterpret_cast<const void*>(&readWords)};
Words g_modsWords = {kWordsVt, "Mods"}, g_exitWords = {kWordsVt, "Exit game"};
constexpr uint32_t kTheirMods = 0x4C415251, kTheirExit = 0x4C415252;
void* standInLookup(void*, uint32_t hash, uint8_t, void*) {
    return hash == kTheirMods ? &g_modsWords : hash == kTheirExit ? &g_exitWords : nullptr;
}
int standInRowAdd(void*, const char*, uint32_t* id) { *id = 1; return 0; }
int standInRowRemove(void*, uint32_t) { return 0; }
int standInTable(void* out, uint32_t size) {
    vp::extenderrows::Api api = {};
    api.size = size;
    api.available = 1;
    api.rowAdd = standInRowAdd;
    api.rowRemove = standInRowRemove;
    memcpy(out, &api, size);
    return 1;
}
void extenderIcons() {
    reset();
    CHECK(vp::extenderrows::takeFrom(standInTable, "Mods", "Exit game"));
    vp::texthook::g_original = standInLookup;
    vp::texthook::g_installed = true;
    void* list = mk();
    at<uint8_t>(list, kPanelMark) = 1;
    g_widgets.clear();
    for (int i = 0; i < 5; i++) g_widgets.push_back(widgetRow(0x1000u + i, false));
    g_widgets.push_back(widgetRow(kSettingsLabel, true));
    g_widgets.push_back(widgetRow(kTheirMods, true));
    g_widgets.push_back(widgetRow(kTheirExit, true));
    publish(list);
    adopt(list);   // nothing was drawn yet
    CHECK(iconOf(g_widgets[5]) == kFromSettings.plain);
    CHECK(iconOf(g_widgets[6]) == kIcon[1].plain && iconOf(g_widgets[7]) == kIcon[2].plain);

    // The language changes in the game: the rows say it, though the extender still holds the words it was asked with.
    auto says = [](uint32_t label) {
        uint64_t table = 0, found = 0;
        return std::string(vp::texthook::wordsOf(vp::texthook::detour(&table, label, 0, &found)));
    };
    CHECK(says(kTheirExit) == "Exit game");
    vp::texthook::set(1, L"Sair do jogo");
    CHECK(says(kTheirExit) == "Sair do jogo" && says(kTheirMods) == "Mods");
    g_rowsOn = true;
    g_list = reinterpret_cast<uintptr_t>(list);
    at<uint64_t>(at<void**>(g_widgets[7], kChildArray)[1], kResolvedOffset) = 0xABCD;
    refreshLabels();   // the menu is up: the row looks its words up again
    CHECK(resolvedOf(g_widgets[7]) == 0 && labelOf(g_widgets[7]) == kTheirExit);
}

void acceptTests() {
    reset();
    static bool answer;
    answer = true;
    onAccept([] { return answer; });
    void* event = mk();
    at<uintptr_t>(event, 0) = g_base + kAcceptEventVt;
    g_routed = 0;
    CHECK(routeDetour(nullptr, event) == 1 && g_routed == 0);   // taken: the game never sees it
    answer = false;
    routeDetour(nullptr, event);
    CHECK(g_routed == 1);                                       // not ours: the game gets it
    void* other = mk();
    at<uintptr_t>(other, 0) = g_base + 0x99;
    answer = true;
    routeDetour(nullptr, other);
    CHECK(g_routed == 2);                                       // not an Accept: always the game's
    g_ok = false;
    routeDetour(nullptr, event);
    CHECK(g_routed == 3);                                       // after a fault the hook only forwards
}
}  // namespace

int main() {
    alone();
    threeModsAddRowsNextToSettings();
    widgetAddedAfterTheScanDoesNotShiftOurs();
    widgetAddedBeforeTheScanStillFindsTheList();
    everythingAtOnce();
    refreshOnlyTouchesOurRows();
    nothingChangesWhenTheListIsNotThere();
    sourceChecks();
    shopLayoutStaysIntact();
    onlyTheSettingsSourceMatches();
    namesRunOut();
    secondOpeningStartsAgain();
    acceptTests();
    extenderIcons();   // last: the rows stay taken from the extender
    if (g_failed) { printf("%d checks failed\n", g_failed); return 1; }
    printf("pause row checks passed\n");
    return 0;
}
