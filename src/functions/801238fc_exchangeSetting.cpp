#include "ported.h"
#include "registry.h"

// 801238fc  s16 exchangeSetting(s16 value)
//
// Stores value to the signed halfword at 801adc82h unless it is zero, and returns what the halfword holds afterwards. So zero is a
// query, and the setting can't be set to zero from here.
//
// Side effects: that halfword.

using namespace game;

namespace {

const Ptr<s16> c_setting{0x801adc82};

}  // namespace

s16 game::exchangeSetting(s16 value) {
    if (value) c_setting[0] = value;
    return c_setting[0];
}

namespace {

// Returns the old one.
s16 exchangeSettingBroken(s16 value) {
    const s16 old = c_setting[0];
    if (value) c_setting[0] = value;
    return old;
}

}  // namespace

PORT(0x801238fc, exchangeSetting, exchangeSettingBroken)
