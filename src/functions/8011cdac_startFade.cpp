#include "ported.h"
#include "registry.h"

// 8011cdac  void startFade(s16 target, s16 steps, u16 what)
//
// Starts a fade from wherever the last one is. Five halfwords at 801acc40h say what goes on: the target at +0, the value it starts from at +2, the steps at +4, and at +8 a 1. The third argument goes to the halfword at 80190e02h.
// With steps 0 the start is set to the target first, so there is nothing to fade; a negative number of steps means 7.
// Then fadeUp (8011cb64h) when the start is under the target, or fadeDown (8011cc88h), with target, start and steps. For 0 steps that isn't a setup but a step of whatever fade was there: a slip, I think, since nothing
// then says that the value is to be the target.
//
// Side effects: those. What it returns is what the other one did, and nobody uses it.

using namespace game;

namespace {

template <s32 usual>
void start(s16 target, s16 steps, u16 what) {
    write<u16>(0x80190e02, what);
    const Ptr<s16> fade{0x801acc40};
    fade[4] = 0;
    fade[0] = target;
    if (steps == 0) fade[1] = target;
    if (steps < 0) steps = usual;
    fade[4] = 1;
    fade[2] = steps;
    const s16 from = fade[1];
    if (from < target) {
        fadeUp(target, from, steps);
    } else {
        fadeDown(target, from, steps);
    }
}

}  // namespace

void game::startFade(s16 target, s16 steps, u16 what) { start<7>(target, steps, what); }

namespace {

// Takes 8 for a negative number.
void startFadeBroken(s16 target, s16 steps, u16 what) { start<8>(target, steps, what); }

}  // namespace

PORT(0x8011cdac, startFade, startFadeBroken)
