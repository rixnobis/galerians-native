#include "ported.h"
#include "registry.h"

// 80134ba4  void removeItem(Scene* scene, s32 number)
//
// The opposite of addItem (80134a9ch): clears a bit of the 64 at +6f8h of the scene, by the low 6 bits of the number. If it was set the entry of the menu goes as well, the one findPicture (801349f0h) finds for the whole number, or the first when there is none, with closeGap (80134a38h), and the count at +7f6h
// goes down by one unless it is zero or less.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 less>
void remove(u32 scene, s32 number) {
    const Ptr<u32> bits{scene + 0x6f8};
    const s32 word = number >> 5 & 1;
    const u32 bit = 1u << (number & 31);
    if (bits[word] & bit) {
        closeGap(scene, findPicture(scene, number));
        Ref<s16> count{scene + 0x7f6};
        if (count > 0) count -= less;
    }
    bits[word] &= ~bit;
}

void removeItem(u32 scene, s32 number) { remove<1>(scene, number); }

// Leaves the count.
void removeItemBroken(u32 scene, s32 number) { remove<0>(scene, number); }

}  // namespace

PORT(0x80134ba4, removeItem, removeItemBroken)
