#include "ported.h"
#include "registry.h"

// 8013055c  s32 isAnyAtThird()
//
// Whether thirdOfStock (801304d8h) is above zero for any of the records of c_stock, of which there are as many as the signed halfword at 801bfc90h says. The ones whose halfword at +8 is negative don't count.
// Returns 1 or 0.
//
// Side effects: none.

using namespace game;

namespace {

template <s16 least>
s32 isAny() {
    for (s32 i = 0; i < read<s16>(0x801bfc90); i++) {
        if (read<s16>((c_stock + i).address() + 8) >= least && thirdOfStock(i) > 0) return 1;
    }
    return 0;
}

s32 isAnyAtThird() { return isAny<0>(); }

// Leaves out the ones with a zero, too.
s32 isAnyAtThirdBroken() { return isAny<1>(); }

}  // namespace

PORT(0x8013055c, isAnyAtThird, isAnyAtThirdBroken)
