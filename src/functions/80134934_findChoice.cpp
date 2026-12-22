#include "ported.h"
#include "registry.h"

// 80134934  s32 findChoice(s32 number)
//
// Looks a number up in the list at 80192d84h, records of 12 bytes that start with a signed halfword, up to the first negative one. Returns the signed halfword at +6 of the first record that has it, or 0.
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

s32 game::findChoice(s32 number) { return find<6>(number); }

namespace {

// Returns the one before.
s32 findChoiceBroken(s32 number) { return find<4>(number); }

}  // namespace

PORT(0x80134934, findChoice, findChoiceBroken)
