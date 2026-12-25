// Recognising the game image (src/shared/game.cpp) in memory laid out like it. Nothing needs the game.
#include "../src/shared/game.cpp"
#include <cstdio>

#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); failed++; } } while (0)

int main() {
    int failed = 0;
    auto* image = static_cast<uint8_t*>(VirtualAlloc(nullptr, kLookPull + 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    uintptr_t at = reinterpret_cast<uintptr_t>(image);
    auto& dos = *reinterpret_cast<IMAGE_DOS_HEADER*>(image);
    dos.e_magic = IMAGE_DOS_SIGNATURE;
    dos.e_lfanew = 0x80;
    auto& nt = *reinterpret_cast<IMAGE_NT_HEADERS64*>(image + 0x80);
    nt.OptionalHeader.SizeOfImage = kImageSize;
    const uint8_t hooked[8] = {0xe9, 0x2b, 0x1c, 0x1a, 0xff, 0x90, 0x90, 0x90};   // another mod's jump over the function

    memcpy(image + kLookPull, hooked, 8);
    CHECK(!isGame(at));   // another build, hooked
    memcpy(image + kLookPull, kPrologue, 8);
    CHECK(isGame(at));    // a rewritten header, the code untouched
    nt.FileHeader.TimeDateStamp = kBuildStamp;
    memcpy(image + kLookPull, hooked, 8);
    CHECK(isGame(at));    // the supported build, hooked before it was looked for
    CHECK(game::attach() && game::base() == at);

    if (!failed) printf("image_test: ok\n");
    return failed ? 1 : 0;
}
