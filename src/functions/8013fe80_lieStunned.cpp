#include "ported.h"
#include "registry.h"

// 8013fe80  void lieStunned(Actor* actor, unused, unused, u32 leftover)
//
// A turn of an actor that can't move, state 20, for as long as the halfword at +175ch says. takeHit (801404b4h) first, and nothing else after a hit. The halfword at +1828h becomes zero.
// While that time lasts, the halfword at +175eh, a second time to come after it, gets 0 to 9, by rand, and 120 more for the player's number, 0, and struggle (80140000h) shortens the first. After that the second one counts: any direction or face button ends it, action 14 of isPressed (80165cech) by those that went down, +181eh.
// When it is zero as well the actor gets up: state 22, the usual speed, and animation 30, or 83 for kind 19 and 92 for kind 21, with setAnimation (8012d2b4h).
// The original returns 1 after a hit, and else nothing in particular.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 more>
void lie(u32 base, u32 leftover) {
    const Actor actor{base};
    if (takeHitWith(base, base, leftover)) return;
    const Ref<u16> first{base + 0x175c};
    Ref<u16> second{base + 0x175e};
    write<u16>(base + 0x1828, 0);
    if (first) {
        second = library::rand() % 10 + (actor.number() ? 0 : more);
        struggle(Ptr<Actor>(base));
        return;
    }
    if (u16(isPressed(14, actor.pressed()))) second = 0;
    if (second) return;
    actor.state() = 22;
    takeUsualSpeed(base);
    const s16 kind = actor.kind();
    giveAnimation(base, kind == 19 ? 83 : kind == 21 ? 92 : 30);
}

}  // namespace

void game::lieStunned(u32 actor, u32, u32, u32 leftover) { lie<120>(actor, leftover); }

namespace {

// Shorter for the player.
void lieStunnedBroken(u32 actor, u32, u32, u32 leftover) { lie<110>(actor, leftover); }

}  // namespace

PORT(0x8013fe80, lieStunned, lieStunnedBroken)
