// What "Save and quit" takes as a save on disk (src/features/exit-game/standalone_autosave.cpp): only a complete container, with
// the manifest written last. A wrong yes here closes the game over an unsaved story.
#include "../src/features/exit-game/standalone_autosave.cpp"
#include "check.h"

static std::string le32s(uint32_t v) { return std::string(reinterpret_cast<const char*>(&v), 4); }

// Exercise the real discovery and snapshot code with a stale installation and a separate active data folder.
static void launcherSaves(const std::wstring& dir, const std::string& manifest) {
    using namespace vp::exit_game::autosave;
    const auto fixture = fs::path(dir) / std::to_wstring(GetTickCount64());
    const fs::path local = fixture / L"Local";
    const fs::path data = fixture / L"Data folder ž";
    const fs::path active = data / L"7952987A" / L"saves";
    const fs::path stale = local / L"OldRunner" / L"data" / L"7952987A" / L"saves";
    const fs::path slot = fs::path(L"user") / L"profile" / L"SARC0015~example";
    auto save = [&](const fs::path& version) {
        fs::create_directories(version);
        writeFile((version / L"0").wstring(), "data");
        writeFile((version / L"blobs").wstring(), le32s(1));
        writeFile((version / L"manifest").wstring(), manifest);
    };
    // Environment changes last only for this test process.
    CHECK(SetEnvironmentVariableW(L"LOCALAPPDATA", local.c_str()));
    CHECK(SetEnvironmentVariableW(L"APPDATA", (fixture / L"Roaming").c_str()));
    CHECK(SetEnvironmentVariableW(L"LARP_DATA_DIR", data.c_str()));
    save(stale / slot / L"v1");
    save(data / L"AnotherTitle" / L"saves" / slot / L"v1");
    save(active / slot / L"v2");
    discoverRoots();
    CHECK(saveRoots.size() == 1 && saveRoots.front() == active);
    const auto before = snapshot();
    CHECK(before.size() == 1 && before.count((active / slot / L"v2" / L"manifest").wstring()));
    save(stale / slot / L"v3");
    CHECK(snapshot() == before);   // a different installation must never confirm this request
    const auto next = active / slot / L"v4";
    save(next);
    const auto after = snapshot();
    CHECK(after.size() == 2 && after.count((next / L"manifest").wstring()));
    std::string why, summary;
    CHECK(verifyContainer(next / L"manifest", why, summary));

    // No earlier manifest to compare with. A launcher still gives us a location to watch.
    const auto fresh = fixture / L"Fresh";
    CHECK(SetEnvironmentVariableW(L"LARP_DATA_DIR", fresh.c_str()));
    discoverRoots();
    const auto empty = snapshot();
    CHECK(empty.empty() && needsManifest(empty));
    save(fresh / L"7952987A" / L"saves" / slot / L"v1");
    CHECK(snapshot().size() == 1);

    auto checkFallback = [](const wchar_t* value, const fs::path& existing) {
        CHECK(SetEnvironmentVariableW(L"LARP_DATA_DIR", value));
        discoverRoots();
        const auto found = snapshot();
        CHECK(found.count(existing.wstring()));
        CHECK(needsManifest(found) && !needsManifest({}));
    };
    checkFallback(L"relative", stale / slot / L"v1" / L"manifest");
    checkFallback(nullptr, stale / slot / L"v1" / L"manifest");
}

int main() {
    using namespace vp::exit_game::autosave;
    const std::wstring dir = testDir(L"autosave");
    vp::openLog(dir.c_str());
    std::string manifest;
    for (const char* s : {"one", "two", "three"}) manifest += le32s(static_cast<uint32_t>(strlen(s))) + s;

    auto write = [&](const wchar_t* name, const std::string& text) { writeFile(dir + name, text); Sleep(30); };
    auto verify = [&] { std::string why, summary; return verifyContainer(fs::path(dir + L"manifest"), why, summary); };

    CHECK(!verify());                              // nothing there
    write(L"blobs", le32s(2));
    write(L"0", "data");
    write(L"manifest", manifest);
    CHECK(!verify());                              // a data file is missing
    write(L"1", "");
    write(L"manifest", manifest);
    CHECK(!verify());                              // or empty
    write(L"1", "header");
    CHECK(!verify());                              // written after the manifest: the save is not committed
    write(L"manifest", manifest);
    CHECK(verify());
    write(L"manifest", manifest.substr(0, manifest.size() - 1));
    CHECK(!verify());                              // cut short
    launcherSaves(dir, manifest);
    return report("autosave_test");
}
