#include "ported.h"
#include "registry.h"

// 80126200  int isAllowed(const Thing* thing)
//
// Returns 0 when bit 2 of the word at thing+3ch is set. Otherwise looks at a bit number, the signed halfword at 801af28ch: returns 1 when it is
// -1, and else the opposite of that bit of the halfword at 801acb64h. The halfword is read signed and the number is taken modulo 32, so
// numbers from 16 to 31 all read bit 15.
//
// Side effects: none. The name is a placeholder: what is being allowed is not visible from here.

using namespace game;

namespace {

s32 allowed(Ptr<Scene> thing) {
    if ((*thing).requests() & 4) return 0;
    const s32 number = read<s16>(0x801af28c);
    if (number == -1) return 1;
    return !((s32(read<s16>(0x801acb64)) >> (number & 31)) & 1);
}

}  // namespace

s32 game::isAllowed(Ptr<Scene> thing) { return allowed(thing); }

namespace {

// Returns the bit, not its opposite.
s32 isAllowedBroken(Ptr<Scene> thing) {
    if ((*thing).requests() & 4) return 0;
    const s32 number = read<s16>(0x801af28c);
    if (number == -1) return 1;
    return (s32(read<s16>(0x801acb64)) >> (number & 31)) & 1;
}

}  // namespace

PORT(0x80126200, isAllowed, isAllowedBroken)
