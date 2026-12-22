#include "ported.h"
#include "registry.h"

// 8012f4dc  Bank* replaceBanks(const u32* notes, s16 kind)
//
// Loads other banks of sounds to where those of kinds 176 and 178 are, whose first number is the halfword at 801bfbd4h (loadBanks, 8012ee60h, sets it). Only when that bank, 28 bytes in the list at 801bfa30h, has samples open, its first halfword not negative: closes them with SsVabClose, by the one at +2.
// How many banks there are and how much they take, the halfword at 80191e88h and the word at 80191e8ch, are put aside, in the words at 801bf7e4h and 801bf7e0h, and set to what they were before that bank: its number, and the word at its +8 less the one at 80191308h, where the memory for banks starts. Then the file, of the archive at
// 801ad0c8h, whose number is the kind, is read (loadAnyhow, 8011c454h) to the address in the word at 80191318h, and loadBanks does the rest. After it the two are put back.
// Returns the address of the bank with the number that was put aside. That is the one behind the last, or whatever was put aside the last time when nothing was done here.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 more>
u32 replace(u32 notes, s16 kind) {
    const u32 banks = 0x801bfa30;
    const s16 first = read<s16>(0x801bfbd4);
    const u32 bank = banks + first * 28;
    const Ref<u32> size(0x80191e8c), keptSize(0x801bf7e0);
    if (read<s16>(bank) >= 0) {
        library::vabClose(read<s16>(bank + 2));
        write<u32>(keptSize.address(), size);
        write<s32>(0x801bf7e4, read<s16>(0x80191e88));
        write<u16>(0x80191e88, first);
        write<u32>(size.address(), read<u32>(bank + 8) - read<u32>(0x80191308));
        loadAnyhow(0x801ad0c8, kind, read<u32>(0x80191318));
        loadBanks(read<u32>(0x80191318), notes, kind, banks, read<u32>(0x80191308));
        write<u32>(size.address(), keptSize);
        write<u16>(0x80191e88, read<u32>(0x801bf7e4));
    }
    return banks + (read<s32>(0x801bf7e4) + more) * 28;
}

}  // namespace

u32 game::replaceBanks(u32 notes, s16 kind) { return replace<0>(notes, kind); }

namespace {

// Returns the one after it.
u32 replaceBanksBroken(u32 notes, s16 kind) { return replace<1>(notes, kind); }

}  // namespace

PORT(0x8012f4dc, replaceBanks, replaceBanksBroken)
