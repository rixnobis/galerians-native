#include "ported.h"
#include "registry.h"

// 80143b34  s32 goSecondAsUsual(Actor* actor)
//
// goSecond (80143a44h) with the variant of the animation that is kept at +1862h of the actor: it goes to +182ch, where that function takes it from. Returns its result.
//
// Side effects: that halfword, and those of goSecond.

using namespace game;

namespace {

template <u32 from>
s32 go(u32 actor) {
    write<u16>(actor + 0x182c, read<u16>(actor + from));
    return goSecond(actor);
}

s32 goSecondAsUsual(u32 actor) { return go<0x1862>(actor); }

// Takes another one.
s32 goSecondAsUsualBroken(u32 actor) { return go<0x1864>(actor); }

}  // namespace

PORT(0x80143b34, goSecondAsUsual, goSecondAsUsualBroken)
