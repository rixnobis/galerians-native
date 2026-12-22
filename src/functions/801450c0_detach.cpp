#include "ported.h"
#include "registry.h"

// 801450c0  s16 detach(Actor* actor, s16 slot)
//
// Frees one of the slots attach (80144ff8h) fills: the halfword becomes -1 and the word zero. Returns the slot's number when the word was
// nonzero, -1 when it was zero already. The number is not checked.
//
// Side effects: that slot.

using namespace game;

namespace {

}  // namespace

s16 game::detach(Ptr<u8> actor, s16 slot) {
    const u32 address = actor.address() + 0x1880 + slot * 8;
    const u32 what = read<u32>(address);
    write<s16>(address + 4, -1);
    write<u32>(address, 0);
    return what ? slot : -1;
}

namespace {

// Always says it freed something.
s16 detachBroken(Ptr<u8> actor, s16 slot) {
    detach(actor, slot);
    return slot;
}

}  // namespace

PORT(0x801450c0, detach, detachBroken)
