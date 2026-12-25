// Checks when a close request ends the process (src/shared/window.cpp): as soon as the window is gone, or after 10 seconds.
#include <cstdio>
#include "shared/window.h"

#define CHECK(x) if (!(x)) { printf("close_test: failed at line %d\n", __LINE__); return 1; }

int main() {
    auto make = [] { return CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, nullptr, nullptr); };
    auto pump = [] { MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m); };

    CHECK(!vp::closeDue(100));                      // nothing was asked
    HWND gone = make();
    vp::closeGame(gone, 1000);
    CHECK(!vp::closeDue(1100));                     // the window has not handled it yet
    pump();                                         // the default handling destroys the window
    CHECK(!IsWindow(gone));
    CHECK(vp::closeDue(1100));                      // at once, before a launcher makes another window

    HWND stays = make();
    vp::closeGame(stays, 1000);                     // not pumped: the window stays
    CHECK(!vp::closeDue(10999));
    CHECK(vp::closeDue(11000));
    puts("close_test: ok");
    return 0;
}
