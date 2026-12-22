#include "ported.h"
#include "registry.h"

// 80147bfc  void setHealth(Actor* actor, u16 health, unused, u32 leftover)
//
// For actors other than the player, whose number at +0 is 0: stores the health at +1824h and also in the scene, in the halfword at +868h + 4 * n, n being the signed halfword at +2 of the actor. That one
// outlasts the actor, so it is how the game knows who is dead when the room is entered again.
// For the player the health isn't touched or even looked at. The first time only, by the halfword at 801cad40h, which goes from 0 to 1, a task starts with the function 80147c70h and the
// address of scene+48h: the end of the game, by the name I give this one. Its second argument isn't given and is what $a3 had.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool remembers>
void set(Ptr<Actor> pointer, u16 health, u32 leftover) {
    const Actor actor = *pointer;
    const u32 shared = c_scene.address() + 0x48;
    if (!actor.number()) {
        const Ref<u16> started{0x801cad40};
        if (started) return;
        write<u16>(started.address(), 1);
        library::startTask(0x80147c70, 0, shared, leftover);
        return;
    }
    if (remembers) write<u16>(shared + read<s16>(actor.base + 2) * 4 + 0x820, health);
    write<u16>(actor.base + 0x1824, health);
}

}  // namespace

void game::setHealth(Ptr<Actor> actor, u16 health, u32, u32 leftover) { set<true>(actor, health, leftover); }

namespace {

// Doesn't tell the scene.
void setHealthBroken(Ptr<Actor> actor, u16 health, u32, u32 leftover) { set<false>(actor, health, leftover); }

}  // namespace

PORT(0x80147bfc, setHealth, setHealthBroken)
