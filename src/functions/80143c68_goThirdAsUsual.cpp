#include "ported.h"
#include "registry.h"

// 80143c68  s32 goThirdAsUsual(Actor* actor, s16 variant)
//
// goThird (80143b58h) with the variant of the animation that is kept at +1862h of the actor: it goes to +182ch, where that function takes it from. It gets the second argument as well, and returns its result.
//
// Side effects: that halfword, and those of goThird.

using namespace game;

namespace {

template <u32 from>
s32 go(u32 actor, s16 variant) {
    write<u16>(actor + 0x182c, read<u16>(actor + from));
    return goThird(actor, variant);
}

s32 goThirdAsUsual(u32 actor, s16 variant) { return go<0x1862>(actor, variant); }

// Takes another one.
s32 goThirdAsUsualBroken(u32 actor, s16 variant) { return go<0x1864>(actor, variant); }

}  // namespace

PORT(0x80143c68, goThirdAsUsual, goThirdAsUsualBroken)
