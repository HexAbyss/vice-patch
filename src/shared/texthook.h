// Texts of our own for the game's labels. A label widget holds a hash and the game looks the hash up in its text tables when it
// draws; this answers a few hashes of ours before the tables are asked (see texthook.cpp).
#pragma once
#include <cstdint>

namespace vp::texthook {
constexpr int kSlots = 8;
bool install();                    // hooks the game's text lookup; false when the game build differs or the hook fails (nothing is changed then)
uint32_t hash(int slot);           // the label hash that shows slot's text, 0 <= slot < kSlots
const char* settingsText();       // the game's own text for its Settings entry (UTF-8), as the last lookup gave it; null before the first
void set(int slot, const wchar_t* text);   // what the slot shows from now on; a label already drawn shows it the next time it is resolved
const char* text(int slot);        // what the slot shows (UTF-8); null before set()
uint32_t extenderHash(int slot);   // the label hash of a script extender's row with the words of slot 0 or 1; 0 until one was looked up
void resolve(uint32_t hash);       // game thread: looks a script extender's label up, so a row of ours is told before it is drawn
}
