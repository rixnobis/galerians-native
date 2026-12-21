#include "registry.h"

// 801461c4  void spend(Actor* actor, int amount)
//
// Subtracts amount from the signed halfword at actor+182eh and stops at zero, unless the halfword at 801af970h is nonzero, in which case it does nothing.
// Only the low 16 bits of the amount count, and the test for going under zero is on the 16-bit result: a difference that wraps to a positive number
// stays. Which of the actor's gauges this is can't be told from here.
//
// Side effects: that halfword. Returns nothing.

using namespace guest;

namespace {

struct Actor : View {
    static constexpr u32 c_size = 0x185c;  // at least
    FIELD(s16, gauge, 0x182e)
};

void spend(Ptr<Actor> actor, s32 amount) {
    if (read<u16>(0x801af970)) return;
    const s16 left = s16((*actor).gauge() - amount);
    (*actor).gauge() = left < 0 ? 0 : left;
}

// Tests the full-width difference.
void spendBroken(Ptr<Actor> actor, s32 amount) {
    if (read<u16>(0x801af970)) return;
    const s32 left = (*actor).gauge() - amount;
    (*actor).gauge() = left < 0 ? 0 : left;
}

}  // namespace

PORT(0x801461c4, spend, spendBroken)
