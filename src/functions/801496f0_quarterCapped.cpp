#include "registry.h"

// 801496f0  int quarterCapped(int value)
//
// (value + 48) / 4, rounded towards zero, and no more than 12. There is no lower limit. The addition wraps.
//
// Side effects: none.

using namespace guest;

namespace {

s32 quarterCapped(s32 value) {
    const s32 quarter = (value + 48) / 4;
    return quarter < 12 ? quarter : 12;
}

// Rounds down.
s32 quarterCappedBroken(s32 value) {
    const s32 quarter = (value + 48) >> 2;
    return quarter < 12 ? quarter : 12;
}

}  // namespace

PORT(0x801496f0, quarterCapped, quarterCappedBroken)
