#include "mesh.h"
#include "registry.h"

// 8018c22c  u32 countTopBits(u32 value)
//
// How many bits of a number are the same from the top on, by the GTE: the number goes to data register 30, and the result is register 31.
//
// Side effects: those two.

using namespace game;

namespace {

template <u32 more>
u32 count(u32 value) {
    gte::setData(30, value);
    return gte::data(31) + more;
}

u32 countTopBits(u32 value) { return count<0>(value); }
u32 countTopBitsBroken(u32 value) { return count<1>(value); }

}  // namespace

PORT(0x8018c22c, countTopBits, countTopBitsBroken)
