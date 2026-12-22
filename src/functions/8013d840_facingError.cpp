#include "ported.h"
#include "registry.h"

// 8013d840  s16 facingError(const Actor* a, const Actor* b)
//
// How far two actors are from facing each other: the angle between b's heading (+1814h) and the direction b keeps for a, plus the same for a with b's, each one brought to half
// a turn at most with wrapAngle (8012cf4ch) and taken without its sign. 0 is face to face and 4096 back to back. The directions are the halfwords at +1792h + 8 * n
// for actor number n, the number being the signed halfword at +0.
//
// Side effects: none.

using namespace game;

namespace {

s32 error(const Actor& who, const Actor& whom) {
    const s32 angle = wrapAngle(who.bearing(s16(whom.number())) - who.heading());
    return angle < 0 ? -angle : angle;
}

s16 facingError(Ptr<Actor> a, Ptr<Actor> b) { return error(*b, *a) + error(*a, *b); }

// Counts one of them twice.
s16 facingErrorBroken(Ptr<Actor> a, Ptr<Actor> b) { return error(*b, *a) * 2; }

}  // namespace

PORT(0x8013d840, facingError, facingErrorBroken)
