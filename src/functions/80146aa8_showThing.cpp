#include "ported.h"
#include "registry.h"

// 80146aa8  void showThing(u32, Thing* thing)
//
// Moves a thing that isn't an actor and draws it. The place at +9cch gets the motion at +9e4h added, three words, and of the push at +9d8h x and z.
// When the thing has a shape for collisions (+0a10h) of kind 1, a box, that is moved first: its corner becomes the place, in whole units, less half its size, rounded toward zero. So the box is where the thing was the last time.
// Then placeThing (80146c08h). Unless bit 15 of the halfword at +0a0ah is set, lightThingWhole (80144718h) and drawThing (8013294ch) follow, with the parts from +0ch on, as many as the halfword at +994h says, and the depth at +9a0h. Each part has its own matrix when the signed halfword at +99eh is 2 or more; a depth of 99 stands for 11 and never has that.
// The first argument isn't used. There is a call to 80146e00h before the place changes, which does nothing.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

template <s32 half>
void show(u32 pointer) {
    const Thing thing{pointer};
    if (const u32 shape = read<u32>(pointer + 0xa10); shape && read<u32>(shape) == BOX) {
        const Ptr<s32> box{read<u32>(shape + 4)};
        box[0] = (thing.place()[0] >> 12) - box[2] / half;
        box[1] = (thing.place()[2] >> 12) - box[3] / half;
    }
    for (s32 i = 0; i < 3; i++) thing.place()[i] += read<s32>(pointer + 0x9e4 + i * 4);
    thing.place()[0] += thing.push()[0];
    thing.place()[2] += thing.push()[2];
    placeThing(pointer);
    if (read<u16>(pointer + 0xa0a) & 0x8000) return;
    lightThingWhole(pointer);
    library::pushMatrix();
    const s16 count = read<s16>(pointer + 0x994), depth = read<s16>(pointer + 0x9a0);
    if (depth == 99) {
        drawThing(pointer + 12, count, 11, 0);
    } else {
        drawThing(pointer + 12, count, depth, s16(thing.shown()) >= 2);
    }
    library::popMatrix();
}

}  // namespace

void game::showThing(u32, u32 thing) { show<2>(thing); }

namespace {

// Has the corner of the box where its middle should be.
void showThingBroken(u32, u32 thing) { show<0x7fffffff>(thing); }

}  // namespace

PORT(0x80146aa8, showThing, showThingBroken)
