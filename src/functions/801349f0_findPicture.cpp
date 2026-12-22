#include "ported.h"
#include "registry.h"

// 801349f0  s16 findPicture(const Scene* scene, s32 number)
//
// Returns the position in the menu of the entry with a number, by the list of signed halfwords at +7a4h of the scene, as many as the one at +7f6h says, or 0 when there is none, which is the first position as well. addItem (80134a9ch) is what fills the list. The number is compared as a whole word.
//
// Side effects: none.

using namespace game;

namespace {

template <s16 none>
s16 find(u32 scene, s32 number) {
    const s16 count = read<s16>(scene + 0x7f6);
    for (s32 i = 0; i < count; i++) {
        if (read<s16>(scene + 0x7a4 + i * 2) == number) return i;
    }
    return none;
}

}  // namespace

s16 game::findPicture(u32 scene, s32 number) { return find<0>(scene, number); }

namespace {

// Tells when there is none.
s16 findPictureBroken(u32 scene, s32 number) { return find<-1>(scene, number); }

}  // namespace

PORT(0x801349f0, findPicture, findPictureBroken)
