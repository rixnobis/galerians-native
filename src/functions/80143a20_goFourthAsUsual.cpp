#include "ported.h"
#include "registry.h"

// 80143a20  s32 goFourthAsUsual(Actor* actor)
//
// goFourth (801438c4h) with the variant of the animation that is kept at +1864h of the actor: it goes to +182ch, where that function takes it from. Returns its result.
//
// Side effects: that halfword, and those of goFourth.

using namespace game;

namespace {

template <u32 from>
s32 go(u32 actor) {
    write<u16>(actor + 0x182c, read<u16>(actor + from));
    return goFourth(actor);
}

s32 goFourthAsUsual(u32 actor) { return go<0x1864>(actor); }

// Takes another one.
s32 goFourthAsUsualBroken(u32 actor) { return go<0x1862>(actor); }

}  // namespace

PORT(0x80143a20, goFourthAsUsual, goFourthAsUsualBroken)
