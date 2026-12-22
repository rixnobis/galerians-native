#include "ported.h"
#include "registry.h"

// 80130364  void storeSecond(s16 number, s16 value)
//
// Stores the value in the second halfword of a record of c_stock, at +0ch of its 24 bytes, when the number is under the signed halfword at 801bfc90h, which is how many there are. A negative number isn't refused.
//
// Side effects: that halfword. Returns nothing.

using namespace game;

namespace {

template <bool last>
void store(s16 number, s16 value) {
    if (number < read<s16>(0x801bfc90) + last) c_stock[number].second() = value;
}

void storeSecond(s16 number, s16 value) { store<false>(number, value); }

// Lets the number after the last one through.
void storeSecondBroken(s16 number, s16 value) { store<true>(number, value); }

}  // namespace

PORT(0x80130364, storeSecond, storeSecondBroken)
