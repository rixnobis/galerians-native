#include "registry.h"

// 80149330  int progressStage()
//
// Sorts the unsigned halfword at 801af96ch into three: 1 for exactly 100, 0 for less than 50, -1 for anything else. The
// name is a guess, as is reading the number as a percentage.
//
// Side effects: none.

using namespace guest;

namespace {

s32 progressStage() {
    const u32 value = read<u16>(0x801af96c);
    return value == 100 ? 1 : value < 50 ? 0 : -1;
}

// Has the last two the wrong way round.
s32 progressStageBroken() {
    const u32 value = read<u16>(0x801af96c);
    return value == 100 ? 1 : value < 50 ? -1 : 0;
}

}  // namespace

PORT(0x80149330, progressStage, progressStageBroken)
