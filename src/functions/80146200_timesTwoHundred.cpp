#include "ported.h"
#include "registry.h"

// 80146200  s16 timesTwoHundred()
//
// Returns the halfword at 801af994h times 200, cut to 16 bits and read as signed.
//
// Side effects: none.

using namespace game;

s16 game::timesTwoHundred() { return s16(read<u16>(0x801af994) * 200); }

namespace {

// Multiplies by a hundred.
s16 timesTwoHundredBroken() { return s16(read<u16>(0x801af994) * 100); }

}  // namespace

PORT(0x80146200, timesTwoHundred, timesTwoHundredBroken)
