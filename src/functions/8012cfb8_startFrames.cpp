#include "ported.h"
#include "registry.h"

// 8012cfb8  void startFrames(Actor* actor, const Frame* frames)
//
// Starts an animation: the first frame at +78h and the current one at +7ch become the one given. The progress, +76h, the body's offset at +17d4h to +17dch and the one at +17e0h to +17e8h are zeroed, and bits 1, 4, 5 and 9 of the flags cleared.
// What the actor was still to turn by, the halfword at +1816h, is added to the heading at +1814h, or with bit 0 of the flags, the mirrored pose, taken away, and zeroed. The heading is kept to 12 bits.
// Then the actor is put where its body was drawn, by placeActor (8012e178h) with the position of the first frame for the step, unless bit 2 of the flags is set, which is cleared, or bit 10 of the halfword at +62h of the frame.
// The halfword at +82h, how far the body is lifted, becomes 150 when bit 11 of the flags is set, which is cleared, and otherwise 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 sign>
void start(u32 pointer, u32 frames) {
    const Actor actor{pointer};
    actor.progress() = 0;
    for (u32 i = 0; i < 6; i++) write<u32>(pointer + 0x17d4 + i * 4, 0);
    actor.flags() &= ~0x232u;
    Ref<u16> turn{pointer + 0x1816};
    const s32 by = actor.flags() & 1 ? sign * turn : s32(turn);
    actor.heading() = (actor.heading() + by) & 0xfff;
    turn = u16(0);
    if (actor.flags() & 4 || read<u16>(frames + 0x62) & 0x400) {
        actor.flags() &= ~4u;
    } else {
        placeActor(pointer, frames);
    }
    actor.lift() = 0;
    if (actor.flags() & 0x800) {
        actor.lift() = 150;
        actor.flags() &= ~0x800u;
    }
    write<u32>(pointer + 0x7c, frames);
    write<u32>(pointer + 0x78, frames);
}

}  // namespace

void game::startFrames(u32 actor, u32 frames) { start<-1>(actor, frames); }

namespace {

// Turns the same way in a mirrored pose.
void startFramesBroken(u32 actor, u32 frames) { start<1>(actor, frames); }

}  // namespace

PORT(0x8012cfb8, startFrames, startFramesBroken)
