#include "ported.h"
#include "registry.h"

// 80162818  int chooseRow(const Bits* bits, int which)
//
// Three pairs of a signed halfword at +4 of the structure and `which` mean something: (2, 17), (3, 7) and (4, 2). For any other pair it returns 0
// and touches nothing. Each has a bit number for testBit (80128600h): 61, 18 and 41. The table at 801939a4h has two rows of
// seven halfwords; the first one is copied to 801cb5bah when the bit is set, the second one when it is clear.
// Returns 1 when the bit is clear and 0 when it is set for (2, 17) and (4, 2), but always 0 for (3, 7).
// The caller goes through all 64 values of `which` and doesn't look at the result. What the numbers stand for is not known from here; a
// place and an object in it would fit.
//
// Side effects: those 14 bytes.

using namespace game;

namespace {

const Ptr<u16> c_rows{0x801939a4}, c_chosen{0x801cb5ba};
constexpr s32 c_columns = 7;

template <bool silent>
s32 choose(Ptr<Bits> bits, s32 which) {
    const s16 place = read<s16>(bits.address() + 4);
    s32 number;
    if (place == 2 && which == 17) {
        number = 61;
    } else if (place == 3 && which == 7) {
        number = 18;
    } else if (place == 4 && which == 2) {
        number = 41;
    } else {
        return 0;
    }
    const s32 row = testBit(bits, number) == 0;
    for (s32 i = 0; i < c_columns; i++) c_chosen[i] = u16(c_rows[row * c_columns + i]);
    return silent && place == 3 ? 0 : row;
}

}  // namespace

s32 game::chooseRow(Ptr<Bits> bits, s32 which) { return choose<true>(bits, which); }

namespace {

// Returns the row for (3, 7) like for the others.
s32 chooseRowBroken(Ptr<Bits> bits, s32 which) { return choose<false>(bits, which); }

}  // namespace

PORT(0x80162818, chooseRow, chooseRowBroken)
