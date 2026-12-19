#include "notes.h"
#include <cctype>
#include <cstring>

namespace vp::update {
std::string pickNote(const Notes& notes, const std::string& locale) {
    auto lower = [](std::string t) { for (char& c : t) c = (char)tolower((unsigned char)c); return t; };
    auto primary = [&](const std::string& t) { return lower(t.substr(0, t.find('-'))); };
    std::string want = lower(locale);
    for (const auto& n : notes) if (lower(n.first) == want) return n.second;
    for (const auto& n : notes) if (!n.first.empty() && primary(n.first) == primary(locale)) return n.second;
    for (const auto& n : notes) if (primary(n.first) == "en") return n.second;
    for (const auto& n : notes) if (n.first.empty()) return n.second;
    return notes.empty() ? std::string() : notes[0].second;
}

std::vector<NoteLine> parseNote(const std::string& note) {
    static const struct { const char* tag; Section section; } kTags[] = {{"[new]", Section::New}, {"[better]", Section::Better}, {"[fix]", Section::Fix}, {"[thanks]", Section::Thanks}};
    std::vector<NoteLine> lines;
    size_t at = 0;
    while (at <= note.size()) {
        size_t end = note.find('\n', at);
        if (end == std::string::npos) end = note.size();
        std::string line = note.substr(at, end - at);
        at = end + 1;
        size_t a = line.find_first_not_of(" \t\r"), b = line.find_last_not_of(" \t\r");
        if (a == std::string::npos) continue;
        line = line.substr(a, b - a + 1);
        Section section = Section::Plain;
        for (const auto& t : kTags) {
            size_t n = strlen(t.tag);
            if (line.size() >= n && _strnicmp(line.c_str(), t.tag, n) == 0) {
                section = t.section;
                size_t rest = line.find_first_not_of(" \t", n);
                line = rest == std::string::npos ? std::string() : line.substr(rest);
                break;
            }
        }
        if (!line.empty()) lines.push_back({section, line});
    }
    return lines;
}
}  // namespace vp::update
