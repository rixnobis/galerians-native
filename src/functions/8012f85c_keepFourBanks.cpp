#include "boot.h"
#include "registry.h"

// 8012f85c  void keepFourBanks()
//
// freeBanks (8012f998h) for the case that there are more than four banks to keep: makes it four, and closes all others. First, for every bank of 28 bytes from 801bfa30h on, from the fifth to the number in the signed halfword at 80191e8ah, its music is ended (endMusic, 80131908h, with 0) if it has any open (hasMusicOpen, 8013196ch). That number is read anew each time, and endMusic takes one from it, so with more than one bank of the kind only some of them get their turn.
// Then it is 4, and so is the one at 80191e88h, how many banks there are. The word at 80191e8ch, how much memory they take, becomes the sum of the words at +0ch and +18h of the four.
// Every bank from the fifth to the 15th that has samples, the signed halfword at +2 not negative, is closed with SsVabClose and emptied (clearBank, 8012eddch). Unlike there, the memory in the SPU isn't given back.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 end>
void keep() {
    const u32 banks = 0x801bfa30;
    const Ref<s16> kept{0x80191e8a};
    for (s32 i = 4; i < kept; i++) {
        if (hasMusicOpen(banks + i * 28, 0)) endMusic(banks + i * 28, 0);
    }
    write<u16>(kept.address(), 4);
    u32 size = 0;
    for (u32 i = 0; i < 4; i++) size += read<u32>(banks + i * 28 + 12) + read<u32>(banks + i * 28 + 24);
    write<u32>(0x80191e8c, size);
    write<u16>(0x80191e88, 4);
    for (s32 i = 4; i < end; i++) {
        const Ptr<Bank> bank{banks + i * 28};
        if ((*bank).samples() < 0) continue;
        library::vabClose((*bank).samples());
        clearBank(bank);
    }
}

void keepFourBanks() { keep<15>(); }

// Stops one before the last.
void keepFourBanksBroken() { keep<14>(); }

}  // namespace

PORT(0x8012f85c, keepFourBanks, keepFourBanksBroken)
