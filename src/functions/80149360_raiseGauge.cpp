#include "ported.h"
#include "registry.h"

// 80149360  void raiseGauge(u32 amount)
//
// Fills the gauge of the player's that goes from 0 to 100, the halfword at +664h of the scene, by the use of power. The halfword at +666h has the fraction, in parts of 999: the amount is added to it, as 16 bits, and the whole 999s
// in it go to the gauge. At 100 or more the gauge stays at 100, and the fraction becomes 100 as well.
// When the halfword at +668h is 1, which so is the state the gauge brings about, none of that is done: instead the player loses one of health, by hurt (80143fcch), if there is any left, whenever the counter of frames at 801e2282h is a multiple of ten.
// With bit 23 of the player's flags set it does nothing at all.
// hurt passes on $a3, which is the address of the scene here. The first of these cases returns 0 and the others nothing in particular; no caller looks.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 parts>
void raise(u32 amount) {
    const u32 scene = c_scene.address();
    if ((*c_actors).flags() & 0x800000) return;
    if (read<u16>(scene + 0x668) == 1) {
        if (read<u16>(0x801e2282) % 10 == 0 && read<s16>(c_actors.address() + 0x1824) > 0) hurt(c_actors, 1, amount, scene);
        return;
    }
    const u16 fraction = read<u16>(scene + 0x666) + amount;
    const u16 gauge = read<u16>(scene + 0x664) + fraction / parts;
    write<u16>(scene + 0x664, gauge < 100 ? gauge : 100);
    write<u16>(scene + 0x666, gauge < 100 ? fraction % parts : 100);
}

}  // namespace

void game::raiseGauge(u32 amount) { raise<999>(amount); }

namespace {

// Counts in thousandths.
void raiseGaugeBroken(u32 amount) { raise<1000>(amount); }

}  // namespace

PORT(0x80149360, raiseGauge, raiseGaugeBroken)
