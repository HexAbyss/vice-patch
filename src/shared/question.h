// A question in the style of the game's own save and load questions: a dark panel at the bottom of the screen with a heading, a
// pink rule, a line of text and the yes and no prompts. It is a transparent window over the game that never takes focus, and
// while it is up the game gets no pad or keyboard input. The Exit game feature and the updater both use it.
#pragma once
#include <windows.h>
#include "shared/input.h"

namespace vp::question {
struct Text {
    const wchar_t* title;
    const wchar_t* body;
    const wchar_t* yes;   // null leaves the prompt out
    const wchar_t* no;
};
enum class Answer { None, Yes, No, Extra };   // Extra: the third prompt of a status panel (X, or a click)

bool init();    // creates the window on the calling thread
bool isOpen();
bool isBusy();
// Keeps a status panel on screen but fully transparent (its window exists, so nothing appears or disappears for the game); false lets it fade in.
void hold(bool on);   // open, or still fading out: keep calling poll() while it is
// A status panel can carry one more prompt at its right end (null removes it).
void setExtra(const wchar_t* label);
// A passive status panel, with no input hold or answer buttons.
void notice(const wchar_t* title, const wchar_t* body, bool loading, bool backHint = false);
void open(const Text& text);   // shows it, and hides the game's input from now until close()
// Call every tick while it is open: draws it (again if the window or the device changed) and reports an answer. Yes is the
// confirm button, Enter or a click on the prompt; No is back, Esc, Backspace or a click. A key already held when it opened does not answer.
Answer poll(HWND game, Device device);
// Changes the text of a status panel that is up, without opening it again (a countdown, say).
void setBody(const wchar_t* body);
// Draws the save strip once into a scratch bitmap (and shows the loading circle at no opacity), so the first real strip does not stall
// the game for a quarter of a second at the click. Call once when the game is running.
void warm(HWND game);
void close();   // hides it and gives the game its input again
}
