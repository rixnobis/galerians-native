#include "ported.h"
#include "registry.h"

// 80129a84  s16 choiceMade()
//
// Which of several answers a text was left with: the signed halfword at 801aff50h, once bits 1 and 3 of the word at 801afed8h are both set, and -1 before.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 both>
s16 made() { return (read<u32>(0x801afed8) & both) == both ? read<s16>(0x801aff50) : s16(-1); }

s16 choiceMade() { return made<10>(); }

// One of them is enough.
s16 choiceMadeBroken() { return made<2>(); }

}  // namespace

PORT(0x80129a84, choiceMade, choiceMadeBroken)
