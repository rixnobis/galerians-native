#include "ported.h"
#include "registry.h"

// 80138018  s32 chooseOther(u32, s16 which)
//
// Tries to choose an entry of a list, by what the signed halfword of its number says, at +7f8h of the scene: 0, 1 and 2 can be chosen when 80134994h, called with the scene and 2, gives something in its low 16 bits, 3 to 6 always, and nothing else. That function returns whether a bit is set in the 64 at
// +6f8h of the scene; no session but this one reaches it, and it stays in the guest.
// When it can be chosen, playSound4 (80131158h), the number of the entry goes to the halfword at 801c1498h and its value to the next one. Otherwise playSound5 (8013119ch). Returns 1 or 0.
// The first argument isn't used.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 free>
s32 pick(s16 which) {
    const s16 value = read<s16>(c_scene.address() + 0x7f8 + which * 2);
    const bool goes = value >= 0 && value < 7 && (value >= free || u16(call<u32>(0x80134994, c_scene, 2)));
    if (!goes) {
        playSound5();
        return 0;
    }
    playSound4();
    write<u16>(0x801c1498, which);
    write<u16>(0x801c149a, value);
    return 1;
}

}  // namespace

s32 game::chooseOther(u32, s16 which) { return pick<3>(which); }

namespace {

// Doesn't ask for 2.
s32 chooseOtherBroken(u32, s16 which) { return pick<2>(which); }

}  // namespace

PORT(0x80138018, chooseOther, chooseOtherBroken)
