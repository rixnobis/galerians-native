#include "ported.h"
#include "registry.h"

// 8012f998  void freeBanks()
//
// Drops the banks of a room and keeps the first ones, as many as the signed halfword at 80191e8ah says. The word at 80191e8ch becomes what the ones kept take, the sum of the words at +0ch and +18h of their records, and
// the halfword at 80191e88h, how many there are, becomes that number.
// Every record from there to the 15th that has samples, the signed halfword at +2 not negative, gives its memory in the SPU back, SpuFree of the address the library has for the samples, is closed with SsVabClose and
// emptied with clearBank (8012eddch).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 last>
void free() {
    const u32 banks = 0x801bfa30;
    const s16 kept = read<s16>(0x80191e8a);
    u32 size = 0;
    for (s32 i = 0; i < kept; i++) size += read<u32>(banks + i * 28 + 0xc) + read<u32>(banks + i * 28 + 0x18);
    write<u32>(0x80191e8c, size);
    write<u16>(0x80191e88, kept);
    for (s32 i = kept; i < last; i++) {
        const u32 bank = banks + i * 28;
        const s16 samples = read<s16>(bank + 2);
        if (samples < 0) continue;
        library::spuFree(library::samplesAt(samples));
        library::vabClose(read<s16>(bank + 2));
        clearBank(Ptr<Bank>(bank));
    }
}

}  // namespace

void game::freeBanks() { free<15>(); }

namespace {

// Stops one before the last.
void freeBanksBroken() { free<14>(); }

}  // namespace

PORT(0x8012f998, freeBanks, freeBanksBroken)
