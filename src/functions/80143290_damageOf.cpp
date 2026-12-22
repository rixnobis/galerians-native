#include "ported.h"
#include "registry.h"

// 80143290  s16 damageOf(const Hit* hit)
//
// How much health a hit costs. A hit is a kind, the byte at +0, and an amount, the signed halfword at +2: for the player's own power that is how long it was charged. The executable has a signed halfword
// for each of the 28 kinds, at 8011abc4h, which the function copies to its stack first.
//   kinds 0 and 9         a base of 14, or 15 or 16 when the halfword at +68ch of the scene, the player's level, is 2 or 3. An amount that is a multiple of 200, zero included, gives base * amount / 120.
//                         Any other gives the base itself from 120 up, and under that base * amount / 120, but at least 1
//   kinds 4 and 27        nothing
//   1, 2, 3, 5, 6, 10     what the table has * amount / 600
//   the others            what the table has
// Divisions round toward zero and the result is cut to 16 bits. A kind of 28 or more would take a halfword from beyond the copy, whatever the caller had on its stack: here that is a fault.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 least>
s16 damage(u32 hit) {
    const u8 kind = read<u8>(hit);
    const s16 amount = read<s16>(hit + 2);
    if (kind >= 28) {
        fault(hit, "no such kind of hit");
        return 0;
    }
    const s16 listed = read<s16>(0x8011abc4 + kind * 2);
    switch (kind) {
        case 0: case 9: {
            const u16 level = read<u16>(c_scene.address() + 0x68c);
            const s32 base = level == 2 ? 15 : level == 3 ? 16 : 14;
            if (amount % 200 == 0) return base * amount / 120;
            const s16 result = amount / 120 ? base : base * amount / 120;
            return result ? result : least;
        }
        case 4: case 27:
            return 0;
        case 1: case 2: case 3: case 5: case 6: case 10:
            return amount * listed / 600;
        default:
            return listed;
    }
}

}  // namespace

s16 game::damageOf(u32 hit) { return damage<1>(hit); }

namespace {

// Lets a weak one do nothing.
s16 damageOfBroken(u32 hit) { return damage<0>(hit); }

}  // namespace

PORT(0x80143290, damageOf, damageOfBroken)
