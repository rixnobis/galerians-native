#include "ported.h"
#include "registry.h"

// 801463fc  int countDown(Meter* meter, const Actor* actor)
//
// Returns 1 while the word at +688h of the first structure is greater than zero, and 0 when it no longer is. In the first case it also takes one off the
// halfword at +68ch, but never below 1, and only when the signed halfword at +1824h of the actor is 100 or less.
//
// Side effects: that halfword.

using namespace game;

namespace {

template <u32 least>
s32 count(Ptr<u8> meter, Ptr<Actor> actor) {
    if (read<s32>(meter.address() + 0x688) <= 0) return 0;
    const u16 left = read<u16>(meter.address() + 0x68c);
    if (read<s16>(actor.address() + 0x1824) <= 100 && left > least) write<u16>(meter.address() + 0x68c, left - 1);
    return 1;
}

}  // namespace

s32 game::countDown(Ptr<u8> meter, Ptr<Actor> actor) { return count<1>(meter, actor); }

namespace {

// Goes down to zero.
s32 countDownBroken(Ptr<u8> meter, Ptr<Actor> actor) { return count<0>(meter, actor); }

}  // namespace

PORT(0x801463fc, countDown, countDownBroken)
