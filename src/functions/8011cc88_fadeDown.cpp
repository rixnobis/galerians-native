#include "ported.h"
#include "registry.h"

// 8011cc88  s32 fadeDown(s16 target, s16 from, s16 steps)
//
// A value that goes down a step at a time. With steps above zero it sets that up: the target at 801acbceh, the value at 801acbcch, zero at 801acbcah, and at 801acbc8h how much the value
// changes in a step, in hundredths, (the difference * 100 / steps), all halfwords. With steps zero or negative it takes one step: the halfword at 801acbcah goes up by the change, and once it is 100 or more
// the value moves by the hundreds in it, not past the target, and the halfword is zero again, so what was over a hundred is lost. The other two arguments aren't used then.
// Returns the value, signed, after a step. After setting it up it returns 0 when the target is zero or negative; otherwise nothing sensible, the 801b0000h that happened to be in $v0.
//
// Side effects: the four halfwords.

using namespace game;

namespace {

const Ref<s16> c_target{0x801acbce}, c_value{0x801acbcc};
const Ref<u16> c_part{0x801acbca}, c_change{0x801acbc8};

template <s32 whole>
s32 fade(s16 target, s16 from, s16 steps) {
    if (steps > 0) {
        write<u16>(c_target.address(), target);
        write<u16>(c_value.address(), from);
        write<u16>(c_part.address(), 0);
        write<u16>(c_change.address(), (from - target) * 100 / steps);
        return target > 0 ? s32(0x801b0000) : 0;
    }
    const s16 part = c_part + c_change;
    write<u16>(c_part.address(), part);
    if (part >= 100) {
        const s16 value = c_value - part / 100;
        write<u16>(c_value.address(), value < c_target ? s16(c_target) : value);
        write<u16>(c_part.address(), part % whole);
    }
    return c_value;
}

}  // namespace

s32 game::fadeDown(s16 target, s16 from, s16 steps) { return fade<1>(target, from, steps); }

namespace {

// Keeps what was over a hundred.
s32 fadeDownBroken(s16 target, s16 from, s16 steps) { return fade<100>(target, from, steps); }

}  // namespace

PORT(0x8011cc88, fadeDown, fadeDownBroken)
