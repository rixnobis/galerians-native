#include "ported.h"
#include "registry.h"

// 80149a20  void showHit(u32 bits, Actor* actor, u32 which)
//
// Starts something to be seen on an actor, by a number from 0 to 7. All but one are tasks startCounted counts, that aren't started when there are six:
//   0  8014a5d0h with 4 and the actor's +3ech
//   3  8015507ch with 1 and its +218h
//   4  8014b324h with 5 and its +400h
//   5  8014e318h, which die (80143e74h) starts as well, by the library's 80184d00h, with the first argument and the number of the actor * 8, and its +218h
//   7  8014ff18h with 0 and the actor
// Nothing for the others and for any other number.
//
// Side effects: what the library does, and the count. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void show(u32 bits, u32 actor, u32 which) {
    if (which == 0) startCounted(0x8014a5d0, 4, actor + 0x3ec);
    if (which == 3) startCounted(0x8015507c, 1, actor + 0x218);
    if (which == 4) startCounted(0x8014b324, 5, actor + 0x400);
    if (which == 5) library::callInTask(0x8014e318, 0, (read<s16>(actor) * 8) | bits, actor + 0x218);
    if (which == last) startCounted(0x8014ff18, 0, actor);
}

void showHit(u32 bits, u32 actor, u32 which) { show<7>(bits, actor, which); }

// Knows it as the one before.
void showHitBroken(u32 bits, u32 actor, u32 which) { show<6>(bits, actor, which); }

}  // namespace

PORT(0x80149a20, showHit, showHitBroken)
