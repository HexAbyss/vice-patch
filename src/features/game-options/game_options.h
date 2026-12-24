#pragma once
#include <windows.h>
#include <string>
namespace vp::game_options {
// Choices run from 5 to 30 minutes in five-minute increments.
constexpr int kLastChoice = 5;
constexpr int kDefaultChoice = 2;
int choice();
std::wstring label(int index);
void load();
void setChoice(int index);
void resetTimer();
// Pause only during the exit flow. A due save waits for gameplay to resume.
bool due(ULONGLONG now, bool suspended, bool canRequest);
}
