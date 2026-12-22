#include "ported.h"
#include "registry.h"

// 8013d4a4  void stopAtWalls(Actor* actor)
//
// Keeps an actor from being moved into something. Its position is three words from +17c8h on, with 12 bits of fraction, and what moves it are two vectors of the same
// kind: one at +17ech, called push here, and one at +17f8h, called motion.
// First y is raised to the word at +180ch when it is less than that; y grows downward if this is a ceiling and upward if it is a floor.
// Then, if there is any push on x or z, or any motion greater than zero on either, it adds position, motion and push on both axes, and asks isBlocked
// (80121580h) about the point, without the fraction. When it is blocked, the x and z of both vectors become zero.
// Motion that is negative on both axes, or zero, isn't checked unless there is a push. For the push the test is for not zero, so it looks like a slip.
//
// Side effects: y, and x and z of the two vectors. Returns nothing.

using namespace game;

namespace {

template <bool slips>
void stop(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const Ptr<s32> position = actor.position(), push = actor.push(), motion = actor.motion();
    if (position[1] <= actor.floor()) position[1] = s32(actor.floor());
    const bool moves = slips ? motion[0] > 0 || motion[2] > 0 : motion[0] || motion[2];
    if (!moves && !push[0] && !push[2]) return;
    if (!blocked((position[0] + motion[0] + push[0]) >> 12, (position[2] + motion[2] + push[2]) >> 12)) return;
    motion[0] = 0;
    motion[2] = 0;
    push[0] = 0;
    push[2] = 0;
}

}  // namespace

void game::stopAtWalls(Ptr<Actor> actor) { stop<true>(actor); }

namespace {

// Checks negative motion like any other.
void stopAtWallsBroken(Ptr<Actor> actor) { stop<false>(actor); }

}  // namespace

PORT(0x8013d4a4, stopAtWalls, stopAtWallsBroken)
