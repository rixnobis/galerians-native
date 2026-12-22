#include "ported.h"
#include "registry.h"

// 8012eddc  void clearBank(Bank* bank)
//
// Empties a record of 28 bytes, one of those play (8012fa98h) and playNoteOf (8012fc18h) index: the halfwords at +0, +2 (the samples) and +14h (the open sequence) become -1, the words at +4 (the
// notes), +8, +0ch, +10h (the sequence) and +18h become 0. The halfword at +16h is left alone.
//
// Side effects: that record. Returns nothing.

using namespace game;

namespace {

template <typename T>
void clear(u32 bank) {
    write<u16>(bank, 0xffff);
    write<u16>(bank + 2, 0xffff);
    for (u32 offset : {4, 8, 0xc, 0x10, 0x18}) write<u32>(bank + offset, 0);
    write<T>(bank + 0x14, T(-1));
}

}  // namespace

void game::clearBank(Ptr<Bank> bank) { clear<u16>(bank.address()); }

namespace {

// Sets all of the word at +14h.
void clearBankBroken(Ptr<Bank> bank) { clear<u32>(bank.address()); }

}  // namespace

PORT(0x8012eddc, clearBank, clearBankBroken)
