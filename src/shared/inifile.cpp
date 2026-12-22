#include "inifile.h"
#include <windows.h>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace vp::inifile {
namespace {
std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t"), b = s.find_last_not_of(" \t\r");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
bool sameName(const std::string& a, const std::string& b) { return _stricmp(a.c_str(), b.c_str()) == 0; }
std::string narrow(const wchar_t* w) { std::string s; for (; *w; w++) s += static_cast<char>(*w); return s; }   // the key names are ASCII

std::vector<std::string> split(const std::string& text) {
    std::vector<std::string> out;
    size_t at = 0;
    while (at < text.size()) {
        size_t nl = text.find('\n', at);
        if (nl == std::string::npos) nl = text.size();
        std::string line = text.substr(at, nl - at);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        out.push_back(line);
        at = nl + 1;
    }
    return out;
}
bool isComment(const std::string& t) { return t.empty() || t[0] == ';' || t[0] == '#' || t.compare(0, 2, "//") == 0; }

// Each line of text as a ; line; with `title`, the first one is the group's name, marked with a bullet.
void comment(std::vector<std::string>& out, const char* text, bool title) {
    std::string t = text, line;
    bool first = true;
    for (size_t i = 0; i <= t.size(); i++) {
        if (i == t.size() || t[i] == '\n') { out.push_back(std::string("; ") + (title && first ? "\xE2\x80\xA2 " : "") + line); line.clear(); first = false; }
        else line += t[i];
    }
}
}  // namespace

bool organize(const std::wstring& path, const char* section, const Block* blocks, int count, const char* otherNote) {
    std::string raw;
    { std::ifstream in(path, std::ios::binary); if (in) raw.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()); }
    if (raw.size() >= 2 && (((uint8_t)raw[0] == 0xFF && (uint8_t)raw[1] == 0xFE) || ((uint8_t)raw[0] == 0xFE && (uint8_t)raw[1] == 0xFF))) return false;   // UTF-16: not touched
    std::string bom;
    if (raw.compare(0, 3, "\xEF\xBB\xBF") == 0) { bom = raw.substr(0, 3); raw.erase(0, 3); }
    std::vector<std::string> all = split(raw);

    const std::string header = std::string("[") + section + "]";
    size_t begin = all.size(), end = all.size();
    for (size_t i = 0; i < all.size(); i++)
        if (sameName(trim(all[i]), header)) {
            begin = i;
            for (end = i + 1; end < all.size() && trim(all[end]).compare(0, 1, "[") != 0; end++) {}
            break;
        }

    // What the section has: the known keys with their values, the lines that are not known keys, and whether the layout's first comment is there.
    std::vector<std::string> known, values;
    for (int b = 0; b < count; b++) for (int k = 0; k < blocks[b].count; k++) { known.push_back(narrow(blocks[b].keys[k].name)); values.push_back(""); }
    std::vector<bool> present(known.size(), false);
    std::vector<std::string> others;
    bool marked = false;
    std::string marker = std::string("; \xE2\x80\xA2 ") + std::string(blocks[0].comment).substr(0, std::string(blocks[0].comment).find('\n'));
    for (size_t i = begin + 1; i < end; i++) {
        std::string t = trim(all[i]);
        if (t == marker) marked = true;
        if (isComment(t)) continue;
        size_t eq = t.find('=');
        std::string name = eq == std::string::npos ? "" : trim(t.substr(0, eq));
        size_t at = 0;
        while (at < known.size() && !sameName(known[at], name)) at++;
        if (at < known.size()) { if (!present[at]) { present[at] = true; values[at] = valueOf(t.substr(eq + 1)); } }
        else others.push_back(all[i]);
    }
    bool complete = begin < all.size() && marked;
    for (bool p : present) complete = complete && p;
    if (complete) return false;

    std::vector<std::string> sec{header, ""};
    size_t n = 0;
    for (int b = 0; b < count; b++) {
        comment(sec, blocks[b].comment, true);
        sec.push_back("");
        for (int k = 0; k < blocks[b].count; k++, n++) {
            const Key& key = blocks[b].keys[k];
            sec.push_back(known[n] + "=" + (present[n] ? values[n] : std::to_string(key.def)) + (key.note ? std::string("\t; ") + key.note : ""));
        }
        sec.push_back("");
    }
    if (!others.empty()) {
        comment(sec, otherNote, true);
        sec.push_back("");
        sec.insert(sec.end(), others.begin(), others.end());
    } else sec.pop_back();

    std::vector<std::string> out;
    if (begin < all.size()) {
        out.assign(all.begin(), all.begin() + begin);
    } else {
        out = all;
        while (!out.empty() && trim(out.back()).empty()) out.pop_back();
        if (!out.empty()) out.push_back("");
    }
    out.insert(out.end(), sec.begin(), sec.end());
    size_t rest = end;
    while (rest < all.size() && trim(all[rest]).empty()) rest++;
    if (rest < all.size()) { out.push_back(""); out.insert(out.end(), all.begin() + rest, all.end()); }

    std::string text = bom;
    for (const std::string& l : out) text += l + "\r\n";
    std::string before;
    for (const std::string& l : all) before += l + "\r\n";
    if (text == bom + before) return false;

    std::wstring temp = path + L".new";
    { std::ofstream o(temp, std::ios::binary | std::ios::trunc); o.write(text.data(), static_cast<std::streamsize>(text.size())); if (!o) { o.close(); DeleteFileW(temp.c_str()); return false; } }
    if (!MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) { DeleteFileW(temp.c_str()); return false; }
    return true;
}

std::string valueOf(const std::string& afterEquals) {
    size_t semi = afterEquals.find(';');
    return trim(semi == std::string::npos ? afterEquals : afterEquals.substr(0, semi));
}

bool setValue(const std::wstring& path, const wchar_t* section, const wchar_t* key, int value) {
    std::string raw;
    { std::ifstream in(path, std::ios::binary); if (in) raw.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()); }
    if (raw.size() >= 2 && (((uint8_t)raw[0] == 0xFF && (uint8_t)raw[1] == 0xFE) || ((uint8_t)raw[0] == 0xFE && (uint8_t)raw[1] == 0xFF))) return false;
    const std::string header = std::string("[") + narrow(section) + "]", name = narrow(key);
    bool inside = false;
    for (size_t at = 0; at < raw.size();) {
        size_t nl = raw.find('\n', at), stop = nl == std::string::npos ? raw.size() : nl;
        std::string line = raw.substr(at, stop - at);
        std::string t = trim(line);
        if (!t.empty() && t[0] == '[') inside = sameName(t, header);
        else if (inside && !isComment(t)) {
            size_t eq = line.find('=');
            if (eq != std::string::npos && sameName(trim(line.substr(0, eq)), name)) {
                size_t semi = line.find(';', eq);
                size_t gap = semi == std::string::npos ? std::string::npos : line.find_last_not_of(" \t", semi - 1);
                std::string keep = semi == std::string::npos ? std::string(line.size() && line.back() == '\r' ? "\r" : "") : line.substr(gap == std::string::npos || gap < eq ? eq + 1 : gap + 1);
                std::string fresh = line.substr(0, eq + 1) + std::to_string(value) + keep;
                std::string text = raw.substr(0, at) + fresh + raw.substr(stop);
                std::wstring temp = path + L".new";
                { std::ofstream o(temp, std::ios::binary | std::ios::trunc); o.write(text.data(), static_cast<std::streamsize>(text.size())); if (!o) { o.close(); DeleteFileW(temp.c_str()); return false; } }
                if (!MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) { DeleteFileW(temp.c_str()); return false; }
                return true;
            }
        }
        if (nl == std::string::npos) break;
        at = nl + 1;
    }
    return false;
}
}  // namespace vp::inifile
