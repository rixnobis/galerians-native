#include "ported.h"
#include "registry.h"

// 80123bc0  s16 pieceNumberAt(s16 which)
//
// Returns the signed halfword with that number in the list at 801ae1f8h. The number isn't checked.
//
// Side effects: none.
//
// No session has called it.

using namespace game;

namespace {

template <u32 list>
s16 at(s16 which) { return read<s16>(list + which * 2); }

s16 pieceNumberAt(s16 which) { return at<0x801ae1f8>(which); }

// The one after it.
s16 pieceNumberAtBroken(s16 which) { return at<0x801ae1fa>(which); }

}  // namespace

PORT(0x80123bc0, pieceNumberAt, pieceNumberAtBroken)
