// The release notes in a manifest: one text, or one per locale.
#pragma once
#include <string>
#include <utility>
#include <vector>

namespace vp::update {
using Notes = std::vector<std::pair<std::string, std::string>>;   // locale ("" for a text meant for everyone) and the text, UTF-8
std::string pickNote(const Notes& notes, const std::string& locale);

// A note is read line by line. A line may start with a tag that says which section it belongs to: [new], [better], [fix] or [thanks]. The tags are
// the same in every language (the page writes the section titles itself); a line without one is plain text.
enum class Section { Plain, New, Better, Fix, Thanks };
struct NoteLine { Section section; std::string text; };
std::vector<NoteLine> parseNote(const std::string& note);   // the one in the player's language, else English, else the first
}
