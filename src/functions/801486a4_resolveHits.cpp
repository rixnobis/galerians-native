#include "ported.h"
#include "registry.h"

// 801486a4  void resolveHits(unused)
//
// Works out who was hit this frame. For the player, the first of the four actors at 801c1778h, and then for each of the others in use (kind, +4, not -1), it calls updateFrameEvent
// (80148b34h), and testHits (801487e8h) between the player and that one. The result of testHits is kept in the word at 801cad50h, which starts at zero, and is the oneWay of the
// next call: once one of the others has hit the player, the ones after it can only be hit.
// Before that it clears the mark of a hit, the halfword at +176eh, of every actor, in use or not, and brings in hits that something else left waiting: the
// halfword at +1770h, when it isn't zero, goes to +176eh, and the word at +1754h to +1750h, the description of the attack.
//   For the player that comes before the tests, and not at all when the word at 801912c4h isn't zero; what was waiting is dropped either way.
//   For the others it comes after the tests, whatever they gave, and waits for the halfword at +176ch to be zero; until then that one goes down by one per call.
// The first argument is only passed on to testHits, which doesn't look at it.
//
// Side effects: those, and what the two functions change. Returns nothing.

using namespace game;

namespace {

template <bool remembers>
void resolve(u32& a3) {
    const Actor player = *c_actors;
    updateFrameEvent(c_actors);
    player.wasHit() = 0;
    if (read<u32>(0x801912c4) == 0 && player.nextHit()) {
        player.wasHit() = u16(player.nextHit());
        player.hitBy() = u32(player.nextHitBy());
    }
    player.nextHit() = 0;
    const Ptr<u32> oneWay{0x801cad50};
    *oneWay = 0;
    for (s32 i = 1; i < 4; i++) {
        const Ptr<Actor> pointer = c_actors + i;
        const Actor other = *pointer;
        other.wasHit() = 0;
        if (other.kind() != -1) {
            updateFrameEvent(pointer);
            a3 = remembers ? u32(*oneWay) : 0;
            *oneWay = testHitsBetween(c_actors, pointer, a3);
        }
        if (!other.nextHit()) continue;
        if (other.hitDelay()) {
            other.hitDelay() -= 1;
            continue;
        }
        other.wasHit() = u16(other.nextHit());
        other.nextHit() = 0;
        other.hitBy() = u32(other.nextHitBy());
    }
}

}  // namespace

void game::resolveHitsOfAll(u32& a3) { resolve<true>(a3); }

namespace {

void resolveHits(u32) {
    u32 ignored = 0;
    resolveHitsOfAll(ignored);
}

// Tests both ways every time.
void resolveHitsBroken(u32) {
    u32 ignored = 0;
    resolve<false>(ignored);
}

}  // namespace

PORT(0x801486a4, resolveHits, resolveHitsBroken)
