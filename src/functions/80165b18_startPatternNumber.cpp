#include "ported.h"
#include "registry.h"

// 80165b18  void startPatternNumber(s16 number)
//
// Like startPattern (80165b84h) for one of the patterns built in: they are 32 bytes each, eight steps, in one of two tables, at 801939ech when the halfword at 801912d8h is zero and
// at 801af56ch otherwise. The number, not checked, is kept in the halfword at 80193df0h. playPattern (801659d8h) then plays it from its first step.
//
// Side effects: the number, the pattern's address at 801ccb30h, the two counters at 80193dech and 80193deeh zeroed, and the halfword at 80193df2h set to 1. Returns nothing.

using namespace game;

namespace {

template <u32 other>
void start(s16 number) {
    write<u16>(0x80193df0, number);
    write<u16>(0x80193dee, 0);
    write<u16>(0x80193dec, 0);
    write<u32>(0x801ccb30, (read<s16>(0x801912d8) ? other : 0x801939ec) + number * 32);
    write<u16>(0x80193df2, 1);
}

}  // namespace

void game::startPatternNumber(s16 number) { start<0x801af56c>(number); }

namespace {

// Only knows the first table.
void startPatternNumberBroken(s16 number) { start<0x801939ec>(number); }

}  // namespace

PORT(0x80165b18, startPatternNumber, startPatternNumberBroken)
