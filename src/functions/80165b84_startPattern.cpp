#include "ported.h"
#include "registry.h"

// 80165b84  void startPattern(u32 pattern)
//
// Stores its argument, an address by the look of it, to the word at 801ccb30h, right before the levels raiseLevel (801657b8h) changes. Zeroes
// the halfwords at 80193dech and 80193deeh and sets the one at 80193df2h to 1.
//
// Side effects: those. Returns nothing.

using namespace game;

void game::startPattern(u32 pattern) {
    write<u16>(0x80193dee, 0);
    write<u16>(0x80193dec, 0);
    write<u32>(0x801ccb30, pattern);
    write<u16>(0x80193df2, 1);
}

namespace {

// Leaves one counter running.
void startPatternBroken(u32 pattern) {
    write<u16>(0x80193dee, 0);
    write<u32>(0x801ccb30, pattern);
    write<u16>(0x80193df2, 1);
}

}  // namespace

PORT(0x80165b84, startPattern, startPatternBroken)
