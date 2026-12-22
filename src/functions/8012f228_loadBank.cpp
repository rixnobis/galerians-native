#include "ported.h"
#include "registry.h"

// 8012f228  bool loadBank(const u32* file, const u32* notes, s16 kind, Bank* bank, u8* memory)
//
// Loads the first bank of a file of sounds, laid out as loadBanks (8012ee60h) describes, by itself: into the record in the fourth argument, always as number 15 for the library, and with its data copied to the start of the memory given. The counts of loadBanks, and its limit, have no part in it, and a sequence is left out: the words at
// +10h and +18h of the record become 0.
// Returns 1, or 0 after three tries, with the record as it was. Every try copies the data again.
//
// Side effects: those, and the library's.

using namespace game;

namespace {

template <s16 number>
s32 load(u32 file, u32 notes, s16 kind, u32 bank, u32 memory) {
    s32 header[7];
    for (s32 i = 0; i < 7; i++) header[i] = read<u32>(file + i * 4);
    const Ptr<u32> offsets{file + 28};
    const u32 data = offsets.address() + header[0];
    const s32 total = header[2] + header[4], size = header[1] + header[3];
    for (s32 tries = 3; tries; tries--) {
        for (s32 i = 0; i < size; i++) write<u8>(memory + i, read<u8>(data + i));
        const u32 head = memory + offsets[0];
        const s16 samples = loadSamples(head, data + offsets[total], number);
        if (samples < 0) continue;
        write<u32>(bank + 8, head);
        write<u32>(bank + 12, sizeOfItem(offsets, 0, total, size));
        write<u16>(bank, kind);
        write<u16>(bank + 2, samples);
        write<u32>(bank + 16, 0);
        write<u32>(bank + 24, 0);
        write<u32>(bank + 4, read<u32>(notes));
        return 1;
    }
    return 0;
}

}  // namespace

s32 game::loadBank(u32 file, u32 notes, s16 kind, u32 bank, u32 memory) { return load<15>(file, notes, kind, bank, memory); }

namespace {

s32 loadBankBroken(u32 file, u32 notes, s16 kind, u32 bank, u32 memory) { return load<14>(file, notes, kind, bank, memory); }

}  // namespace

PORT(0x8012f228, loadBank, loadBankBroken)
