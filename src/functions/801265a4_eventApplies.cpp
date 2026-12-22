#include "ported.h"
#include "registry.h"

// 801265a4  int eventApplies(unused, const Event* event, u32 cause)
//
// Says whether an event of the room can go off for a cause. The cause has a kind in its low halfword and a number in its high one, signed. The word at +4 of the
// event has its type in the low byte and a number in the high halfword, signed:
//   1  cause kind 0, and the player's state (+185ch of the actor at 801c1778h) 0 or 1
//   2  the same, and bit 14 of the player's flags clear, and the button of action 6 (see isPressed, 80165cech) among those the player just pressed: the one to examine with
//   3  cause kind 2, number 6
//   4  cause kind 2, any number
//   5  cause kind 2, with the event's number
//   6  cause kind 1, with the event's number
// Any other type always applies.
// Returns 1 or 0. The first argument is not looked at.
//
// Side effects: none.

using namespace game;

namespace {

template <bool checksNumber>
s32 applies(Ptr<u32> event, u32 cause) {
    const u32 word = event[1];
    const u32 kind = cause & 0xffff;
    const s32 wanted = s32(word) >> 16, number = s32(cause) >> 16;
    const Actor player = *c_actors;
    switch (word & 0xff) {
        case 1:
            return kind == 0 && player.state() < 2;
        case 2:
            return kind == 0 && !(player.flags() & 0x4000) && player.state() < 2 && isPressed(6, player.pressed());
        case 3:
            return kind == 2 && number == 6;
        case 4:
            return kind == 2;
        case 5:
            return kind == 2 && (!checksNumber || number == wanted);
        case 6:
            return kind == 1 && (!checksNumber || number == wanted);
        default:
            return 1;
    }
}

}  // namespace

s32 game::eventApplies(u32, Ptr<u32> event, u32 cause) { return applies<true>(event, cause); }

namespace {

// Lets any number through.
s32 eventAppliesBroken(u32, Ptr<u32> event, u32 cause) { return applies<false>(event, cause); }

}  // namespace

PORT(0x801265a4, eventApplies, eventAppliesBroken)
