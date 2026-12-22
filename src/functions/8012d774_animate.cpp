#include "ported.h"
#include "registry.h"

// 8012d774  void animate(Actor* actor)
//
// Moves an actor's animation on by one step and works out the pose. Nothing is done with bit 17 of the flags set.
// Unless the current frame is the last, by bit 15 of its halfword at +62h, the progress at +76h, in hundredths of a frame, goes up by the speed at +74h. For each whole frame in it the current one, at +7ch, moves on by one, 100 bytes. On getting to the last one that ends, with bit 1 of the flags set, or, when that frame has bit 12, the animation starts again (startFrames, 8012cfb8h, with +78h), which also
// zeroes the progress. The hundredths that are left are kept.
// Then poseActor (8012da70h), and what is left of going over from the pose before, for as many frames as the halfword at +17b8h says, out of the number at +17bah: it goes down by one, if it is above 0, and the height of part 0, the halfword at +0c2h of the part, moves toward the one before, at +0d6h, by that part of the difference, and with bit 7 of the flags x and z do too, at +0c0h and +0c4h.
// And always the angles of parts 1 to 15 with turnToward (8012dd18h), from the ones just worked out to those at +0d4h, for part 1 from the nearest form.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 perFrame>
void work(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const u32 base = actor.base;
    if (actor.flags() & 0x20000) return;
    const auto current = [&] { return read<u32>(base + 0x7c); };
    if (!(read<u16>(current() + 0x62) & 0x8000)) {
        const auto whole = [&] { return s16(actor.progress()) / 100; };
        actor.progress() = actor.progress() + read<u16>(base + 0x74);
        for (s32 i = 0; i < whole(); i++) {
            write<u32>(base + 0x7c, current() + perFrame);
            const u16 marks = read<u16>(current() + 0x62);
            if (!(marks & 0x8000)) continue;
            if (marks & 0x1000) {
                startFrames(base, read<u32>(base + 0x78));
            } else {
                actor.flags() |= 2;
                i = 100;
            }
        }
        actor.progress() = s16(actor.progress()) % 100;
    }
    poseActor(pointer);

    const Ref<s16> left{base + 0x17b8}, total{base + 0x17ba};
    if (left > 0) {
        const Ptr<s16> now{base + 0x148}, before{base + 0x15c};
        const auto part = [&](s32 axis) { return divide((before[axis] - now[axis]) * left, total); };
        write<u16>(left.address(), left - 1);
        now[1] = now[1] + part(1);
        if (actor.flags() & 0x80) {
            const s32 x = part(0), z = part(2);
            now[0] = now[0] + x;
            now[2] = now[2] + z;
        }
    }
    for (s32 i = 1; i < 16; i++) {
        const u32 angles = actor.parts()[i].angles().address();
        turnToward(Ptr<Rotation>(angles + 20), Ptr<Rotation>(angles), left, total, i == 1);
    }
}

}  // namespace

void game::animate(Ptr<Actor> actor) { work<100>(actor); }

namespace {

// Leaves every other frame out.
void animateBroken(Ptr<Actor> actor) { work<200>(actor); }

}  // namespace

PORT(0x8012d774, animate, animateBroken)
