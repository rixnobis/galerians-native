#include "ported.h"
#include "registry.h"

// 801302f0  void storeFirst(s16 number, s16 value)
//
// Stores the value in the first halfword of a record of c_stock, at +14h of its 24 bytes, when the number is under the signed halfword at 801bfc90h, which is how many there are. A negative number isn't refused.
//
// Side effects: that halfword. Returns nothing.

using namespace game;

namespace {

template <bool last>
void store(s16 number, s16 value) {
    if (number < read<s16>(0x801bfc90) + last) c_stock[number].first() = value;
}

void storeFirst(s16 number, s16 value) { store<false>(number, value); }

// Lets the number after the last one through.
void storeFirstBroken(s16 number, s16 value) { store<true>(number, value); }

}  // namespace

PORT(0x801302f0, storeFirst, storeFirstBroken)
