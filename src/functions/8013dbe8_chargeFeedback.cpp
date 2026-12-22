#include "ported.h"
#include "registry.h"

// 8013dbe8  void chargeFeedback(Actor* actor)
//
// What goes with charging power, for the player: plays number 5 of the bank the word at 801bfa08h points at, on the next voice, when the word at +66ch of the scene, the drug in use, is 1; calls drainGauge (80146228h) for that drug;
// and starts a pattern of the pad's vibration (startPattern, 80165b84h) that says how far the charge is, the halfword at +182eh of the actor, which it keeps at +1830h and, with bit 10 of the flags, at +182ah and +1828h too.
//   with a drug in use    pattern 80192f70h, whose byte at +2 is set to 60 plus charge * 255 / 600, at most 255
//   without               80192f90h when the charge is the most the level allows, timesTwoHundred (80146200h), or else 80192fb0h
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 least>
void feedback(Ptr<Actor> pointer) {
    const u32 actor = pointer.address(), scene = c_scene.address();
    if (read<u32>(scene + 0x66c) == 1) playBank(Ptr<Bank>(read<u32>(0x801bfa08)), 0, 5, -1);
    drainGauge(Ptr<u8>(scene), Ptr<u8>(actor));
    const u16 charge = read<u16>(actor + 0x182e);
    write<u16>(actor + 0x1830, charge);
    if ((*pointer).flags() & 0x400) {
        write<u16>(actor + 0x182a, charge);
        write<u16>(actor + 0x1828, charge);
    }
    if (read<u32>(scene + 0x66c)) {
        const s16 strength = read<s16>(actor + 0x1830) * 255 / 600 + least;
        write<u8>(0x80192f72, strength < 256 ? strength : 255);
        startPattern(0x80192f70);
    } else {
        startPattern(timesTwoHundred() == read<s16>(actor + 0x1830) ? 0x80192f90 : 0x80192fb0);
    }
}

}  // namespace

void game::chargeFeedback(Ptr<Actor> actor) { feedback<60>(actor); }

namespace {

// Starts from less.
void chargeFeedbackBroken(Ptr<Actor> actor) { feedback<50>(actor); }

}  // namespace

PORT(0x8013dbe8, chargeFeedback, chargeFeedbackBroken)
