#include "ported.h"
#include "registry.h"

// 80134874  u32 findItem(s32 number)
//
// Looks the number up in the table at 80192d84h, records of 12 bytes with a signed halfword to compare at +0, and returns the word at +8 of the first that has it. A negative one ends the table,
// and then it returns 0. The callers have the number of an item; the word looks like an address, of what the item is about.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 field>
u32 find(s32 number) {
    for (u32 record = 0x80192d84;; record += 12) {
        const s16 id = read<s16>(record);
        if (id < 0) return 0;
        if (id == number) return read<u32>(record + field);
    }
}

}  // namespace

u32 game::findItem(s32 number) { return find<8>(number); }

namespace {

// Returns the word before.
u32 findItemBroken(s32 number) { return find<4>(number); }

}  // namespace

PORT(0x80134874, findItem, findItemBroken)
