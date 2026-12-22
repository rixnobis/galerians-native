#include "ported.h"
#include "registry.h"

// 8011cb64  s32 fadeUp(s16 target, s16 from, s16 steps)
//
// A value that goes up a step at a time. With steps above zero it sets that up: the target at 801acbc6h, the value at 801acbc4h, zero at 801acbc2h, and at 801acbc0h how much the value
// changes in a step, in hundredths, (the difference * 100 / steps), all halfwords. With steps zero or negative it takes one step: the halfword at 801acbc2h goes up by the change, and once it is 100 or more
// the value moves by the hundreds in it, not past the target, and the halfword is zero again, so what was over a hundred is lost. The other two arguments aren't used then.
// Returns the value, signed, after a step. After setting it up it returns 0 when the target is zero or negative; otherwise nothing sensible, the 801b0000h that happened to be in $v0.
//
// Side effects: the four halfwords.

using namespace game;

namespace {

const Ref<s16> c_target{0x801acbc6}, c_value{0x801acbc4};
const Ref<u16> c_part{0x801acbc2}, c_change{0x801acbc0};

template <s32 whole>
s32 fade(s16 target, s16 from, s16 steps) {
    if (steps > 0) {
        write<u16>(c_target.address(), target);
        write<u16>(c_value.address(), from);
        write<u16>(c_part.address(), 0);
        write<u16>(c_change.address(), (target - from) * 100 / steps);
        return target > 0 ? s32(0x801b0000) : 0;
    }
    const s16 part = c_part + c_change;
    write<u16>(c_part.address(), part);
    if (part >= 100) {
        const s16 value = c_value + part / 100;
        write<u16>(c_value.address(), value > c_target ? s16(c_target) : value);
        write<u16>(c_part.address(), part % whole);
    }
    return c_value;
}

}  // namespace

s32 game::fadeUp(s16 target, s16 from, s16 steps) { return fade<1>(target, from, steps); }

namespace {

// Keeps what was over a hundred.
s32 fadeUpBroken(s16 target, s16 from, s16 steps) { return fade<100>(target, from, steps); }

}  // namespace

PORT(0x8011cb64, fadeUp, fadeUpBroken)
