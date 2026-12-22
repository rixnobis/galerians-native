#include "ported.h"
#include "registry.h"

// 80143fcc  void hurt(Actor* actor, s16 amount, unused, u32 leftover)
//
// Takes health from an actor, the halfword at +1824h. For kinds 0 and 36, the player's, an amount of two or more also goes to countDown (801463fch), with the scene.
// The halfword at +1826h is a limit: when it isn't zero, the health doesn't go under it. When it is, and the health is zero or less, the health becomes zero, and for every kind but 0 setHealth (80147bfch)
// is called with -1, so that is the number for dead. What that one passes on in $a3 is what this was called with.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 least>
void hurtBy(Ptr<Actor> pointer, s16 amount, u32 leftover) {
    const Actor actor = *pointer;
    const Ref<s16> health{actor.base + 0x1824};
    write<u16>(health.address(), health - amount);
    if ((actor.kind() == 0 || actor.kind() == 36) && amount >= least) countDown(Ptr<u8>(c_scene.address()), pointer);
    const s16 limit = read<s16>(actor.base + 0x1826);
    if (limit) {
        if (limit >= health) write<u16>(health.address(), limit);
        return;
    }
    if (health > 0) return;
    write<u16>(health.address(), 0);
    if (actor.kind() != 0) setHealth(pointer, 0xffff, 0, leftover);
}

}  // namespace

void game::hurt(Ptr<Actor> actor, s16 amount, u32, u32 leftover) { hurtBy<2>(actor, amount, leftover); }

namespace {

// Counts an amount of one too.
void hurtBroken(Ptr<Actor> actor, s16 amount, u32, u32 leftover) { hurtBy<1>(actor, amount, leftover); }

}  // namespace

PORT(0x80143fcc, hurt, hurtBroken)
