#include "ported.h"
#include "registry.h"

// 8014c58c  void pointOfBody(const Actor* actor, u32 which, s16* out)
//
// Gives one of 32 points of an actor's body as three halfwords, for something to be attached to it. The parts of the actor have at +9ch three words, the place of
// their joint, and at +88h a 3 by 3 matrix of halfwords, 4096 for one.
//   0 to 14   the joint of parts 1 to 15
//   15        part 3's plus 80 along the second axis of its matrix: 80 * m[i][1] / 4096
//   16 to 26  halfway from a joint to another, by stepToward (8014c4a4h):
//             3-2, 5-4, 8-7, 4-3, 7-3, 10-1, 13-1, 10-11, 13-14, 6-5, 9-8
//   27 to 30  a third of the way: 12-11, 15-14, 11-12, 14-15
//   31        part 3's plus 40 along the second axis and 60 along the third
// Each product is divided by itself, rounding toward zero. Everything is cut to 16 bits. From 32 on nothing is written.
// So part 3 would be the head, 15 the top of it and 31 the face.
//
// Side effects: the three halfwords. Returns nothing.

using namespace game;

namespace {

struct Way {
    u8 from, to, steps;
};

constexpr Way c_ways[15] = {{3, 2, 2},   {5, 4, 2},   {8, 7, 2}, {4, 3, 2}, {7, 3, 2},   {10, 1, 2},  {13, 1, 2}, {10, 11, 2},
                            {13, 14, 2}, {6, 5, 2},   {9, 8, 2}, {12, 11, 3}, {15, 14, 3}, {11, 12, 3}, {14, 15, 3}};

template <s32 forward>
void point(Ptr<Actor> actor, u32 which, Ptr<u16> out) {
    const Ptr<Part> parts = (*actor).parts();
    if (which < 15) {
        for (s32 axis = 0; axis < 3; axis++) out[axis] = u16(parts[which + 1].joint()[axis]);
    } else if (which == 15 || which == 31) {
        const Part head = parts[3];
        for (s32 axis = 0; axis < 3; axis++) {
            const s32 up = head.matrix()[axis * 3 + 1], front = head.matrix()[axis * 3 + 2];
            const s32 offset = which == 15 ? up * 80 / 4096 : up * 40 / 4096 + front * forward / 4096;
            out[axis] = u16(head.joint()[axis] + offset);
        }
    } else if (which < 31) {
        const Way way = c_ways[which - 16];
        stepToward(parts[way.from].joint(), parts[way.to].joint(), out, way.steps);
    }
}

}  // namespace

void game::pointOfBody(Ptr<Actor> actor, u32 which, Ptr<u16> out) { point<60>(actor, which, out); }

namespace {

// Is not as far forward for the last one.
void pointOfBodyBroken(Ptr<Actor> actor, u32 which, Ptr<u16> out) { point<40>(actor, which, out); }

}  // namespace

PORT(0x8014c58c, pointOfBody, pointOfBodyBroken)
