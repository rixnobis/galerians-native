#include "ported.h"
#include "registry.h"

// 8011cffc  void loadIntoSlot(s16 slot, s16 number)
//
// Reads a file of the archive at 801ad140h (loadMeanwhile, 8011c2a4h) to the place a slot has for it. The slots are at 80190e94h, 8 bytes each: the number of the file that is in it, and the address of a word with the address of the place. Afterwards the number is written down there.
// If the file is in it already nothing happens, but only for slot 1 and those from 4 on: 0, 2 and 3 are read again every time.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 last>
void load(s16 slot, s16 number) {
    const u32 record = 0x80190e94 + slot * 8;
    if (read<s32>(record) == number && slot != 0 && slot != 2 && slot != last) return;
    loadMeanwhile(0x801ad140, number, read<u32>(read<u32>(record + 4)));
    write<s32>(record, number);
}

}  // namespace

void game::loadIntoSlot(s16 slot, s16 number) { load<3>(slot, number); }

namespace {

// Leaves slot 3 as it is, too.
void loadIntoSlotBroken(s16 slot, s16 number) { load<2>(slot, number); }

}  // namespace

PORT(0x8011cffc, loadIntoSlot, loadIntoSlotBroken)
