#include "ported.h"
#include "registry.h"

// 80145ae8  s32 measureTurn(Actor* actor, s32 target)
//
// Works out how far an actor has to turn from its heading, the halfword at +1814h, to another one, 4096 to a turn, and puts it in the halfword at +1818h. Returns 1 when it is there already, and then writes nothing if the two are the same, and otherwise 0.
// The difference, target less heading, is used as it is up to half a turn. When the target is more than 2048 below the heading it is 4096 more, the shorter way around. When it is more than 2048 above it is 4096 less the difference, which has the right size but the wrong sign.
//
// Side effects: that halfword.

using namespace game;

namespace {

template <bool rightSign>
s32 measure(u32 base, s32 target) {
    const Actor actor{base};
    const s16 heading = actor.heading();
    s16 turn = target - heading;
    if (!turn) return 1;
    if (turn < 0) {
        if (target < heading - 2048) turn += 4096;
    } else if (target > heading + 2048) {
        turn = rightSign ? turn - 4096 : 4096 - turn;
    }
    write<u16>(base + 0x1818, turn);
    return turn == 0;
}

}  // namespace

s32 game::measureTurn(u32 actor, s32 target) { return measure<false>(actor, target); }

namespace {

// Goes the right way around.
s32 measureTurnBroken(u32 actor, s32 target) { return measure<true>(actor, target); }

}  // namespace

PORT(0x80145ae8, measureTurn, measureTurnBroken)
