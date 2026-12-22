#include "ported.h"
#include "registry.h"

// 8012da70  void poseActor(Actor* actor)
//
// Puts an actor in the pose of its animation. The word at +7ch points at the current frame (see decodeFrame, 801236a8h) and the next one is
// right after it. The halfword at +76h is how far along it is from the one to the other, in hundredths; when the current frame is marked as the last, by bit 15
// of its halfword at +62h, there is nothing after it and it is taken as it is.
// A frame has 16 triples of halfwords. The first is where the body is, the others angles, one per part. The parts of the actor are 244 bytes each from +88h
// on, with their three angles at +0c0h, and part 0 keeps the position there.
//   Position: each coordinate goes from the next frame's to the current one's, difference * weight / 100 rounded toward zero, where the weight is 100 less the
//     progress. The halfword at +82h is added to y. x changes sign when bit 0 of the flags at +1858h is set.
//   Actors of kind 35 (+4) get parts 1 to 7, copied from the next frame as they are: neither weight nor flags matter.
//   The others get parts 1 to 15. Each takes the triple mapPartIndex (8012cf68h) gives, starts from the next frame's and is turned with
//     turnToward (8012dd18h) toward the current one's by weight/100, for parts 1, 4 and 7 from the nearest form. With bit 0 of the flags set, the second and third
//     angles then change sign. So that bit mirrors the pose: the other hand moves.
//
// Side effects: those halfwords of the parts. Returns nothing.

using namespace game;

namespace {

template <bool mirrors>
void pose(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const Ptr<Frame> frame = actor.frame();
    const Ptr<u16> now = frame[0].values(), next = frame[1].values();
    const bool last = frame[0].flags() & 0x8000;
    const s16 weight = last ? 100 : 100 - actor.progress();
    const auto between = [&](s32 i) { return u16(next[i] + (s16(now[i]) - s16(next[i])) * weight / 100); };
    const bool mirrored = actor.flags() & 1;

    const Ptr<u16> position = actor.parts()[0].angles();
    position[0] = between(0);
    position[1] = u16(between(1) + actor.lift());
    position[2] = between(2);
    if (mirrored) position[0] = u16(-position[0]);

    if (actor.kind() == 35) {
        for (s32 i = 1; i < 8; i++) {
            const Ptr<u16> angles = actor.parts()[i].angles();
            for (s32 axis = 0; axis < 3; axis++) angles[axis] = u16(next[i * 3 + axis]);
        }
        return;
    }
    for (s32 i = 1; i < 16; i++) {
        const Ptr<u16> angles = actor.parts()[i].angles();
        const s32 triple = mapPartIndex(pointer, i) * 3;
        for (s32 axis = 0; axis < 3; axis++) angles[axis] = u16(next[triple + axis]);
        const bool nearest = i == 1 || i == 4 || i == 7;
        turnToward(Ptr<Rotation>((now + triple).address()), Ptr<Rotation>(angles.address()), weight, 100, nearest);
        if (mirrors && mirrored) {
            angles[1] = u16(-angles[1]);
            angles[2] = u16(-angles[2]);
        }
    }
}

}  // namespace

void game::poseActor(Ptr<Actor> actor) { pose<true>(actor); }

namespace {

// Swaps the parts for a mirrored pose and forgets to turn them the other way.
void poseActorBroken(Ptr<Actor> actor) { pose<false>(actor); }

}  // namespace

PORT(0x8012da70, poseActor, poseActorBroken)
