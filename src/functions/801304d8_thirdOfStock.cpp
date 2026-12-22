#include "ported.h"
#include "registry.h"

// 801304d8  s16 thirdOfStock(s16 which)
//
// Returns the signed halfword at +12h of one of the seven records of c_stock, 24 bytes each from 801bfbe8h on. The number isn't checked.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 offset>
s16 get(s16 which) { return read<s16>((c_stock + which).address() + offset); }

}  // namespace

s16 game::thirdOfStock(s16 which) { return get<0x12>(which); }

namespace {

// The halfword after it.
s16 thirdOfStockBroken(s16 which) { return get<0x14>(which); }

}  // namespace

PORT(0x801304d8, thirdOfStock, thirdOfStockBroken)
