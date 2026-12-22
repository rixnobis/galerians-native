#include "ported.h"
#include "registry.h"

// 801496c4  s32 quarterAndSix(s32 value)
//
// A quarter of a value, toward zero, and 6, but at least 12.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <s32 least>
s32 quarter(s32 value) {
    const s32 result = value / 4 + 6;
    return result < least ? least : result;
}

s32 quarterAndSix(s32 value) { return quarter<12>(value); }

// Not as much at least.
s32 quarterAndSixBroken(s32 value) { return quarter<11>(value); }

}  // namespace

PORT(0x801496c4, quarterAndSix, quarterAndSixBroken)
