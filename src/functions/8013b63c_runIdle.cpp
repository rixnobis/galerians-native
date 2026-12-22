#include "ported.h"
#include "registry.h"

// 8013b63c  void runIdle(Scene* scene, Actor* actor, unused, u32 leftover)
//
// A turn of an actor that decides nothing, a function runHandler (8013b7e8h) can call: it finishes what it is doing. The buttons at +181ch, +181eh and +1820h and the time at +175ch become zero, and unless bit 17 of the flags is set the function for the state goes on, the same ones as in runPlayer (80121c4ch):
//   2 swing, 3 strike, 4 recover, 5 readyPower, 6 chargePower, 7 followPower, 8 finishPower, 9 putAwayPower, 10 firePower, 12 stagger, 13 8013f50ch, 14 suffer, 20 lieStunned, 22 leaveState, 34 8013e928h, 35 8013f000h, the three with an address not ported, and in the states 0 and 1 it stands (stand, 80143c94h).
// Nothing for the others. All of them get the two arguments and the $a3 this has.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void run(u32 scene, u32 base, u32 a3) {
    const Actor actor{base};
    write<u16>(base + 0x175c, 0);
    for (u32 offset = 0x181c; offset <= last; offset += 2) write<u16>(base + offset, 0);
    if (actor.flags() & 0x20000) return;
    const auto inGuest = [&](u32 function) { call(function, base, base, 0, a3); };
    switch (actor.state()) {
        case 0:
        case 1: return stand(base);
        case 2: swing(base, 0, 0, a3); return;
        case 3: strike(base, 0, 0, a3); return;
        case 4: recover(base, 0, 0, a3); return;
        case 5: readyPower(scene, base, 0, a3); return;
        case 6: chargePower(scene, base, 0, a3); return;
        case 7: followPower(scene, base, 0, a3); return;
        case 8: finishPower(scene, base, 0, a3); return;
        case 9: putAwayPower(scene, base); return;
        case 10: firePower(scene, base, 0, a3); return;
        case 12: stagger(base, 0, 0, a3); return;
        case 13: return inGuest(0x8013f50c);
        case 14: suffer(base, 0, 0, a3); return;
        case 20: lieStunned(base, 0, 0, a3); return;
        case 22: leaveState(Ptr<Actor>(base)); return;
        case 34: return inGuest(0x8013e928);
        case 35: return inGuest(0x8013f000);
    }
}

void runIdle(u32 scene, u32 actor, u32, u32 leftover) { run<0x1820>(scene, actor, leftover); }

// Leaves what was let go.
void runIdleBroken(u32 scene, u32 actor, u32, u32 leftover) { run<0x181e>(scene, actor, leftover); }

}  // namespace

PORT(0x8013b63c, runIdle, runIdleBroken)
