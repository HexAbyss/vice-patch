// The game keeps its pause menu texts in memory, in UTF-16 and also in UTF-8 ("Photo Studio", "Settings", "Estúdio de fotos",
// "Configurações"), among the objects the pause menu's HUD component leads to. A language is told from which of its words for two
// of the entries are found there as whole strings. The language can change while the game runs (it reloads its texts behind its
// loading screen), so the search is made again each time the pause menu opens, and the latest answer is the one kept.
// Only Portuguese and English were checked against the game; the others are the translations the exit feature uses, plus the
// other common words, and give no answer when the game words them differently.
#include "gamelang.h"
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_set>
#include <vector>
#include "game.h"
#include "log.h"

namespace vp::gamelang {
namespace {
struct Words { const wchar_t* locale; std::vector<const wchar_t*> studio, settings; };
const Words kWords[] = {
    {L"pt-BR", {L"Estúdio de fotos"}, {L"Configurações"}},
    {L"en-US", {L"Photo Studio"}, {L"Settings"}},
    {L"es-ES", {L"Estudio de fotos", L"Estudio fotográfico"}, {L"Ajustes", L"Configuración"}},
    {L"fr-FR", {L"Studio photo"}, {L"Paramètres", L"Réglages"}},
    {L"de-DE", {L"Fotostudio"}, {L"Einstellungen"}},
    {L"it-IT", {L"Studio fotografico", L"Studio foto"}, {L"Impostazioni"}},
    {L"pl-PL", {L"Studio fotograficzne", L"Fotostudio"}, {L"Ustawienia"}},
    {L"ru-RU", {L"Фотостудия"}, {L"Настройки"}},
    {L"tr-TR", {L"Fotoğraf stüdyosu"}, {L"Ayarlar"}},
    {L"ja-JP", {L"フォトスタジオ"}, {L"設定"}},
    {L"ko-KR", {L"포토 스튜디오"}, {L"설정"}},
    {L"zh-CN", {L"照片工作室"}, {L"设置"}},
    {L"zh-TW", {L"相片工作室"}, {L"設定"}},
};
constexpr int kLocales = sizeof kWords / sizeof kWords[0];

struct Needle { int locale; std::wstring wide; std::string utf8; bool studio; };
std::vector<Needle> g_needles;
std::unordered_set<wchar_t> g_first16;
bool g_first8[256];
std::atomic<int> g_state;   // 0 not started, 1 running, 2 answered, 3 searched without an answer
std::atomic<const wchar_t*> g_result{nullptr};
std::atomic<bool> g_viaText{false};

bool copyMem(void* dst, uintptr_t src, size_t n) {
    return game::copy(dst, src, n);
}

void buildNeedles() {
    for (int l = 0; l < kLocales; l++)
        for (int studio = 0; studio < 2; studio++)
            for (const wchar_t* w : studio ? kWords[l].studio : kWords[l].settings) {
                std::wstring wide = w;
                int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
                std::string u8(n - 1, 0);
                WideCharToMultiByte(CP_UTF8, 0, w, -1, u8.data(), n, nullptr, nullptr);
                g_needles.push_back({l, wide, u8, studio == 1});
                g_first16.insert(wide[0]);
                if (studio) g_first8[(uint8_t)u8[0]] = true;   // the settings word is read as UTF-16 only: as UTF-8 it turns up inside names like SettingsProfile
            }
}

DWORD WINAPI search(void*) {
    ULONGLONG began = GetTickCount64();
    uintptr_t base = game::base();
    uintptr_t comp = game::hudComponent(0x01c46ad2);
    if (!base || !comp) { log("gamelang: the pause menu's component is not there yet"); g_state = 3; return 0; }
    uintptr_t end = base + reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew)->OptionalHeader.SizeOfImage;
    if (g_needles.empty()) buildNeedles();
    int score[kLocales] = {};
    std::vector<uintptr_t> order{comp};
    std::unordered_set<uint64_t> seen{comp};
    for (size_t i = 0; i < order.size() && order.size() < 500000; i++) {
        uint8_t buf[0x200 + 4];
        memset(buf + 0x200, 0, 4);
        if (!copyMem(buf, order[i], 0x200)) continue;
        for (size_t o = 0; o + 8 <= 0x200; o += 8) {
            uint64_t p;
            memcpy(&p, buf + o, 8);
            if (p >= 0x10000 && (p >> 47) == 0 && (p & 7) == 0 && !(p >= base && p < end) && seen.insert(p).second) order.push_back(p);
        }
        for (size_t o = 0; o < 0x200; o++) {
            if (!(o % 2)) {
                wchar_t first;
                memcpy(&first, buf + o, 2);
                if (g_first16.count(first))
                    for (const Needle& nd : g_needles) {
                        size_t bytes = nd.wide.size() * 2;
                        if (o + bytes + 2 <= sizeof buf && !memcmp(buf + o, nd.wide.data(), bytes) && !buf[o + bytes] && !buf[o + bytes + 1])
                            score[nd.locale]++;
                    }
            }
            if (g_first8[buf[o]])
                for (const Needle& nd : g_needles)
                    if (nd.studio && buf[o] == (uint8_t)nd.utf8[0] && o + nd.utf8.size() < 0x200 && !memcmp(buf + o, nd.utf8.data(), nd.utf8.size()) && !buf[o + nd.utf8.size()])
                        score[nd.locale]++;
        }
    }
    int best = -1;
    for (int l = 0; l < kLocales; l++)
        if (score[l] > 0 && (best < 0 || score[l] > score[best])) best = l;
    if (best < 0) { log("gamelang: no pause menu text found among %zu objects", order.size()); g_state = 3; return 0; }
    if (g_viaText) return 0;   // the menu's own text already answered, and is the better source
    const wchar_t* before = g_result;
    log("gamelang: the game shows %ls (%d matches among %zu objects, %llu ms)%s", kWords[best].locale, score[best], order.size(), static_cast<unsigned long long>(GetTickCount64() - began),
        before && before != kWords[best].locale ? ", the language changed" : "");
    g_result = kWords[best].locale;
    g_state = 2;
    return 0;
}
}  // namespace

void fromText(const char* settings) {
    if (!settings) return;
    wchar_t wide[96];
    if (!MultiByteToWideChar(CP_UTF8, 0, settings, -1, wide, 96)) return;
    const Words* found = nullptr;
    for (const Words& w : kWords)
        for (const wchar_t* word : w.settings)
            if (!wcscmp(wide, word)) {
                if (found && found != &w) return;   // two languages write it alike (Japanese and Traditional Chinese): the memory search tells them apart
                found = &w;
            }
    if (!found) return;
    if (g_result != found->locale) log("gamelang: the game's word for Settings is \"%ls\": %ls%s", wide, found->locale, g_result ? ", the language changed" : "");
    g_result = found->locale;
    g_state = 2;
    g_viaText = true;
}

void start() {
    if (g_viaText) return;   // the menu's own text answers; no memory search
    if (g_state.exchange(1) == 1) return;   // a search is already running
    HANDLE t = CreateThread(nullptr, 0, search, nullptr, 0, nullptr);
    if (t) CloseHandle(t); else g_state = 3;
}

const wchar_t* detected() { return g_result; }
bool failed() { return g_state == 3; }
}  // namespace vp::gamelang
