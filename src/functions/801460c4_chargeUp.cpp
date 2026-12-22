#include "ported.h"
#include "registry.h"

// 801460c4  void chargeUp(Actor* actor, s16 rate)
//
// Adds to the charge at +182eh of an actor, and stops it at timesTwoHundred (80146200h). The step is a halfword from one of three tables of four, 8 bytes each, from 80193130h on, by the rate: the second table when the halfword at 801af994h,
// the level, is 2, the third when it is 3, and the first otherwise. Between the two raiseGauge (80149360h) is called with 1: charging costs.
// The sum is cut to 16 bits, and compared with the limit as signed. timesTwoHundred is asked before all that.
//
// Side effects: the charge, and those of raiseGauge. Returns nothing.

using namespace game;

namespace {

template <u32 second>
void charge(u32 actor, s16 rate) {
    const s16 limit = timesTwoHundred();
    const u16 level = read<u16>(0x801af994);
    const u32 table = level == 2 ? second : level == 3 ? 0x80193140 : 0x80193130;
    const u16 step = read<u16>(table + rate * 2);
    raiseGauge(1);
    const s16 sum = read<u16>(actor + 0x182e) + step;
    write<u16>(actor + 0x182e, limit < sum ? limit : sum);
}

}  // namespace

void game::chargeUp(u32 actor, s16 rate) { charge<0x80193138>(actor, rate); }

namespace {

// Is as slow at level 2 as at level 1.
void chargeUpBroken(u32 actor, s16 rate) { charge<0x80193130>(actor, rate); }

}  // namespace

PORT(0x801460c4, chargeUp, chargeUpBroken)
