#include "ported.h"
#include "registry.h"

// 80146c08  void placeThing(Thing* thing)
//
// Works out where a thing is, for drawing it, on the library's stack of matrices, which is as before at the end.
// As long as the signed halfword at +99eh is below 2, the matrix is made: at the place at +9cch, 4096ths rounded toward zero, turned by the halfwords at +9f0h around y, +9f2h around x and +9f4h around z, in this order and through wrapAngle (8012cf4ch), and scaled by the word at +998h, in percent, all
// three ways. But when the kind of actor 1 is 5 and bit 17 of its flags is set, it is made whatever that halfword says, and the place is the one the thing had when it was last drawn, the three words at +0a8h: nothing moves.
// Then, by the halfword again: with 1, 80146e08h, and it becomes 2; with 2, 80146f54h; and otherwise placePart (801457e4h) for the thing's own part, at +0ch. No session has called those two, and they stay in the guest.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void place(u32 thing) {
    const Thing view{thing};
    library::pushMatrix();
    const bool still = c_actors[1].kind() == 5 && c_actors[1].flags() & 0x20000;
    if (still || s16(view.shown()) < 2) {
        library::loadMatrix(0);
        if (still) {
            library::moveMatrix(read<s32>(thing + 0xa8), read<s32>(thing + 0xac), read<s32>(thing + 0xb0));
        } else {
            library::moveMatrix(view.place()[0] / 4096, view.place()[1] / 4096, view.place()[2] / 4096);
        }
        for (s32 i = 0; i < count; i++) library::turnMatrixAround(wrapAngle(view.angles()[i]), "yxz"[i]);
        library::scaleMatrix(view.scale(), view.scale(), view.scale());
    }
    if (view.shown() == 1) {
        call(0x80146e08, thing);
        view.shown() = 2;
    } else if (view.shown() == 2) {
        call(0x80146f54, thing);
    } else {
        placePart(0, thing + 0x0c);
    }
    library::popMatrix();
}

}  // namespace

void game::placeThing(u32 thing) { place<3>(thing); }

namespace {

// Doesn't turn around z.
void placeThingBroken(u32 thing) { place<2>(thing); }

}  // namespace

PORT(0x80146c08, placeThing, placeThingBroken)
