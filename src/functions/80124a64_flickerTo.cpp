#include "ported.h"
#include "registry.h"

// 80124a64  void flickerTo(const s16* target)
//
// Has the shade of the 36 primitives setShade (8012386ch) knows flicker, like a lamp that is switched on, until it is what the halfword at the address says. Runs next to a task (callInTask, 80184d00h), for 40 frames (80184f24h).
// In eleven of them, by the table at 8011a4b0h, the shade becomes a part of the way from what it was at the beginning, exchangeSetting (801238fch) of 0, to there: 5, 25, 50, 75 or 100 hundredths, which are five halfwords at 8011a4a0h. In frame 0 it is 5, in 19 it is 75, in 20 25, in 24, 28, 30 and 33 75, in 25, 29 and 32 50, and in 35 100. exchangeSetting gets it, and then setShade.
// The target is read each time. It also copies the three bytes at 801c7a80h to its stack, a colour, and does nothing with them.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 full>
void flicker(Ptr<s16> target) {
    struct Step {
        s16 frame, part;
    };
    static constexpr Step c_steps[] = {{0, 5}, {19, 75}, {20, 25}, {24, 75}, {25, 50}, {28, 75}, {29, 50}, {30, 75}, {32, 50}, {33, 75}, {35, full}};
    const s16 from = exchangeSetting(0);
    for (s16 frame = 0; frame < 40; frame++) {
        for (const Step& step : c_steps) {
            if (step.frame != frame) continue;
            const s16 shade = from + (target[0] - from) * step.part / 100;
            exchangeSetting(shade);
            setShade(shade);
        }
        library::nextCall();
    }
}

void flickerTo(Ptr<s16> target) { flicker<100>(target); }

// Doesn't get there.
void flickerToBroken(Ptr<s16> target) { flicker<99>(target); }

}  // namespace

PORT(0x80124a64, flickerTo, flickerToBroken)
