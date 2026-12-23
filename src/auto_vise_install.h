#pragma once
#include <windows.h>
namespace vp {
void ensureVisePlugin(HMODULE self);
bool isVisePlugin(HMODULE self);
bool isUpdateHelper();
}
