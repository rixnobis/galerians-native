#include "ported.h"
#include "registry.h"

// 80134a9c  void addItem(Scene* scene, s32 number)
//
// Sets a bit of the 64 at +6f8h of the scene, by the low 6 bits of the number. If it wasn't set before there is also a new entry in two lists behind that, for the menu, by the count at +7f6h: the number itself in the halfwords at +7a4h, and in the records of 4 bytes at +700h 32 times the place of the entry, and 0.
// The count goes up by one as long as it is below 40. So the entry behind the last one there is room for is written again and again.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 most>
void add(u32 scene, s32 number) {
    const Ptr<u32> bits{scene + 0x6f8};
    const s32 word = number >> 5 & 1;
    const u32 bit = 1u << (number & 31);
    if (!(bits[word] & bit)) {
        const Ref<s16> count(scene + 0x7f6);
        const s16 place = count;
        write<u16>(scene + 0x7a4 + place * 2, number);
        write<u16>(scene + 0x700 + place * 4, place * 32);
        write<u16>(scene + 0x702 + place * 4, 0);
        if (count < most) write<s16>(scene + 0x7f6, count + 1);
    }
    write<u32>(bits.address() + word * 4, bits[word] | bit);
}

}  // namespace

void game::addItem(u32 scene, s32 number) { add<40>(scene, number); }

namespace {

void addItemBroken(u32 scene, s32 number) { add<39>(scene, number); }

}  // namespace

PORT(0x80134a9c, addItem, addItemBroken)
