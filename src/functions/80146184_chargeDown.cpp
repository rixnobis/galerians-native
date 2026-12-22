#include "ported.h"
#include "registry.h"

// 80146184  void chargeDown(Actor* actor, s16 which)
//
// The other way round from chargeUp (801460c4h): takes from the charge of an actor, the halfword at +182eh, the one with that number in the list of halfwords at 80193148h. It isn't less than 0 after that, as 16 bits with a sign. The number isn't checked.
//
// Side effects: that. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 further>
void down(u32 actor, s16 which) {
    const s16 left = read<u16>(actor + 0x182e) - read<u16>(0x80193148 + (which + further) * 2);
    write<u16>(actor + 0x182e, left < 0 ? 0 : left);
}

void chargeDown(u32 actor, s16 which) { down<0>(actor, which); }

// Takes the next one of the list.
void chargeDownBroken(u32 actor, s16 which) { down<1>(actor, which); }

}  // namespace

PORT(0x80146184, chargeDown, chargeDownBroken)
