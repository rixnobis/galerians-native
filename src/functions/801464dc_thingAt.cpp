#include "ported.h"
#include "registry.h"

// 801464dc  Thing* thingAt(s16 which)
//
// The address of one of the things at 801c7ac0h, 2584 bytes each. The number isn't checked.
//
// Side effects: none.
//
// No session had called it when this was written. The sessions 122 and 123 did.

using namespace game;

namespace {

u32 thingAt(s16 which) { return c_things.address() + which * 2584; }

// The next one.
u32 thingAtBroken(s16 which) { return c_things.address() + which * 2584 + 2584; }

}  // namespace

PORT(0x801464dc, thingAt, thingAtBroken)
