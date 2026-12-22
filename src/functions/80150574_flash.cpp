#include "ported.h"
#include "registry.h"

// 80150574  void flash(Scene*, Actor* actor, s16 slot)
//
// One of the functions lightActor (80144a3ch) calls: lights an actor from the place at 801cafb0h, by addLight (801452ech) with a range of 1200. The colour is one of a list, 4 bytes each, by the halfword at 801cafbch, from 801935c8h on when the halfword at 801cafa0h is 7 or more, and from 8019359ch on
// otherwise. The word at 801cafbch then goes up by one, so it is the next one the next time, and when the fourth byte of the colour is 1 it was the last: the slot is freed (detach, 801450c0h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 range>
void light(u32 actor, s16 slot) {
    const u32 list = read<s16>(0x801cafa0) >= 7 ? 0x801935c8 : 0x8019359c;
    const Ptr<u8> colour{list + read<s16>(0x801cafbc) * 4};
    addLight(actor, Ptr<s32>(0x801cafb0), colour, range);
    write<u32>(0x801cafbc, read<u32>(0x801cafbc) + 1);
    if (colour[3] == 1) detach(Ptr<u8>(actor), slot);
}

void flash(u32, u32 actor, s16 slot) { light<1200>(actor, slot); }

void flashBroken(u32, u32 actor, s16 slot) { light<1300>(actor, slot); }

}  // namespace

PORT(0x80150574, flash, flashBroken)
