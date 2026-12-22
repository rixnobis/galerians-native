#include "ported.h"
#include "registry.h"

// 801348f4  s32 findFound(s32 number)
//
// Looks a number up in the list at 80192d84h, the one of findChoice (80134934h), records of 12 bytes that start with a signed halfword, up to the first negative one. Returns the signed halfword at +2 of the first record that has it, or 0: the text for it when it is found, by its callers.
// The argument is compared as a whole word.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 offset>
s32 find(s32 number) {
    for (u32 record = 0x80192d84; read<s16>(record) >= 0; record += 12) {
        if (read<s16>(record) == number) return read<s16>(record + offset);
    }
    return 0;
}

}  // namespace

s32 game::findFound(s32 number) { return find<2>(number); }

namespace {

// Returns the one after.
s32 findFoundBroken(s32 number) { return find<4>(number); }

}  // namespace

PORT(0x801348f4, findFound, findFoundBroken)
