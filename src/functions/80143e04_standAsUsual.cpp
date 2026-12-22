#include "ported.h"
#include "registry.h"

// 80143e04  void standAsUsual(Actor* actor)
//
// stand (80143c94h) with the variant of the animation that is kept at +1860h of the actor: it goes to +182ch, where that function takes it from.
//
// Side effects: that halfword, and those of stand. Returns nothing.

using namespace game;

namespace {

template <u32 from>
void go(u32 actor) {
    write<u16>(actor + 0x182c, read<u16>(actor + from));
    stand(actor);
}

void standAsUsual(u32 actor) { go<0x1860>(actor); }

// Takes another one.
void standAsUsualBroken(u32 actor) { go<0x1864>(actor); }

}  // namespace

PORT(0x80143e04, standAsUsual, standAsUsualBroken)
