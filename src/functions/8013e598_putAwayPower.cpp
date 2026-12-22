#include "ported.h"
#include "registry.h"

// 8013e598  s32 putAwayPower(Scene* scene, Actor* actor)
//
// The function for the use of power for state 9, when the button was let go before it went off: the sound on voice 0 stops (80130970h) in any case, and takeHit (801404b4h). After a hit the result is 1, else 0, and then 75 is spent (801461c4h), and when the animation has ended, by bit 1 of the flags, the state becomes 0 and jumpBack gets 8.
// takeHit gets in $a3 what stopping the sound leaves there.
//
// 801476f4  void jumpBack(s16 count)
//
// Puts a number in the count of the history of buttons, the halfword at 801afdeah, so that the next time the buttons are read (readButtons, 8014751ch) is one of the last presses again.
//
// Side effects: those.

using namespace game;

namespace {

void jumpBack(s16 count) { write<u16>(0x801afdea, count); }
void jumpBackBroken(s16 count) { write<u16>(0x801afdea, count + 1); }

}  // namespace

void game::jumpInHistory(s16 count) { jumpBack(count); }

namespace {

template <s32 amount>
s32 end(u32 base) {
    const Actor actor{base};
    stopVoice0();
    if (takeHitWith(base, base, leftoverA3())) return 1;
    spend(base, amount);
    if (!(actor.flags() & 2)) return 0;
    jumpInHistory(8);
    actor.state() = 0;
    return 0;
}

}  // namespace

s32 game::putAwayPower(u32, u32 actor) { return end<75>(actor); }

namespace {

// Spends more.
s32 putAwayPowerBroken(u32, u32 actor) { return end<120>(actor); }

}  // namespace

PORT(0x801476f4, jumpBack, jumpBackBroken)
PORT(0x8013e598, putAwayPower, putAwayPowerBroken)
