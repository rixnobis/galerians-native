#include "registry.h"

// 80146228  void drainGauge(Gauges* gauges, const Actor* actor)
//
// The word at gauges+66ch picks one of the words from +670h on, and that one goes down, to zero at the least. How much depends on which it is and on the
// signed halfword at actor+182eh, the one spend (801461c4h) lowers:
//   0  the halfword times 16 / 200      1  the halfword / 8      2  the halfword / 10      anything else  1
// Divisions round towards zero, and whatever comes out, at least 1 is taken.
//
// Side effects: that word. Returns nothing.

using namespace guest;

namespace {

template <s32 least>
void drain(Ptr<u8> gauges, Ptr<u8> actor) {
    const s32 which = read<s32>(gauges.address() + 0x66c);
    const s32 value = read<s16>(actor.address() + 0x182e);
    s32 amount = which == 0 ? value * 16 / 200 : which == 1 ? value / 8 : which == 2 ? value / 10 : 1;
    if (amount < least) amount = least;
    const Ptr<s32> gauge{gauges.address() + 0x670 + which * 4};
    const s32 left = *gauge - amount;
    *gauge = left < 0 ? 0 : left;
}

void drainGauge(Ptr<u8> gauges, Ptr<u8> actor) { drain<1>(gauges, actor); }

// Can take nothing.
void drainGaugeBroken(Ptr<u8> gauges, Ptr<u8> actor) { drain<0>(gauges, actor); }

}  // namespace

PORT(0x80146228, drainGauge, drainGaugeBroken)
