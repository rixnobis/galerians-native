#include "ported.h"
#include "registry.h"

// 80146228  void drainGauge(Gauges* gauges, const Actor* actor)
//
// The word at gauges+66ch picks one of the words from +670h on, and that one goes down, to zero at the least. How much depends on which it is and on the
// signed halfword at actor+182eh, the one spend (801461c4h) lowers:
//   0  the halfword times 16 / 200      1  the halfword / 8      2  the halfword / 10      anything else  1
// Divisions round towards zero, and whatever comes out, at least 1 is taken.
//
// The difference is stored before it is tested, and the index is read again for the test. With an index of -1 the gauge is the index itself, so
// the test is then made on another word; the first try missed that.
//
// Side effects: that word. Returns nothing.

using namespace game;

namespace {

template <s32 least>
void drain(Ptr<u8> gauges, Ptr<u8> actor) {
    const Ptr<s32> index{gauges.address() + 0x66c}, first = index + 1;
    const s32 which = *index;
    const s32 value = read<s16>(actor.address() + 0x182e);
    s32 amount = which == 0 ? value * 16 / 200 : which == 1 ? value / 8 : which == 2 ? value / 10 : 1;
    if (amount < least) amount = least;
    first[which] -= amount;
    if (first[*index] < 0) first[*index] = 0;
}

}  // namespace

void game::drainGauge(Ptr<u8> gauges, Ptr<u8> actor) { drain<1>(gauges, actor); }

namespace {

// Can take nothing.
void drainGaugeBroken(Ptr<u8> gauges, Ptr<u8> actor) { drain<0>(gauges, actor); }

}  // namespace

PORT(0x80146228, drainGauge, drainGaugeBroken)
