#include "ported.h"
#include "registry.h"

// 8013d410  void showActor(Actor* actor)
//
// Draws an actor: its light (lightActor, 80144a3ch), and then drawActor (801321dch) with depth 12 and the light matrix, with the library's stack of matrices as before at the end.
// When the signed halfword at +13aah isn't zero, actors of kinds 0, 36 and 38 get something else drawn: one more part, the 18th, of which only what is from +10c0h on counts, by 801874c8h and 8018b52ch, the second with 12, under the matrix at +1144h alone. By the kinds, 0 being the player, it may be something held.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

template <s32 depth>
void show(u32 actor) {
    lightActor(actor);
    library::pushMatrix();
    drawActor(actor, depth, 1);
    const s16 kind = Actor{actor}.kind();
    if (read<s16>(actor + 0x13aa) && (kind == 0 || kind == 36 || kind == 38)) {
        library::loadMatrix(actor + 0x1144);
        call(0x801874c8, actor + 0x10c0);
        call(0x8018b52c, actor + 0x10c0, 12);
    }
    library::popMatrix();
}

}  // namespace

void game::showActor(u32 actor) { show<12>(actor); }

namespace {

void showActorBroken(u32 actor) { show<13>(actor); }

}  // namespace

PORT(0x8013d410, showActor, showActorBroken)
