#include "ported.h"
#include "registry.h"

// 8012ee60  bool loadBanks(const u32* file, const u32* notes, s16 kind, Bank* banks, u8* memory)
//
// Loads the banks of sounds in a file, behind the ones there are. The file starts with seven words, followed by a table of offsets:
//   [0] where the data starts, from the table on      [1] and [3] the sizes of two pieces of it, one behind the other
//   [2] how many offsets the first entries take, heads of banks; as many of the second behind them, sequences; [4] how many offsets there are before those of the samples, less [2]
//   [6] how many banks. The sixth word isn't used
// Of kinds 176 and 178, [1] counts as the most any of them has had, the signed halfword at 80191e90h, which is raised to it; so these banks take the same room every time.
// The two pieces are copied to the memory, behind the bytes already used, the word at 80191e8ch. Samples stay in the file; they go to the SPU. If that makes more than 19000h, nothing is done and 0 returned.
// Then for each bank loadSamples (8012ecb8h) takes the head from the copy and the samples from the file, with the number of the bank, counted from the first of all (80191e88h). If one can't be loaded all of it starts again from the copying, three times in all, and then 0 is returned.
// The bank's record, 28 bytes: the kind at +0, the number of its samples at +2, its notes at +4, from the list in the second argument, the head at +8 and its size at +0ch (sizeOfItem, 8012ee04h), and the sequence and its size at +10h and +18h, both 0 if its offset is.
// For kinds 176 and 178 the halfword at 801bfbd4h becomes the number of the file's first bank. The counter of this loop is the word at 801bf7dch.
// In the end the banks and the bytes are added to those there are, and 1 is returned.
//
// Side effects: those, and the library's.

using namespace game;

namespace {

template <u32 most>
s32 load(u32 file, u32 notes, s16 kind, u32 banks, u32 memory) {
    const Ptr<u16> firstBank{0x80191e88};
    const Ptr<u32> used{0x80191e8c}, index{0x801bf7dc};
    s32 header[7];
    for (s32 i = 0; i < 7; i++) header[i] = read<u32>(file + i * 4);
    const Ptr<u32> offsets{file + 28};
    const u32 data = offsets.address() + header[0];
    const s32 heads = header[2], total = header[2] + header[4];
    const bool shared = kind == 176 || kind == 178;
    if (shared) {
        const Ptr<s16> largest{0x80191e90};
        if (largest[0] < header[1]) largest[0] = header[1];
        header[1] = largest[0];
    }
    const s32 size = header[1] + header[3];

    for (s32 tries = 3; tries; tries--) {
        if (*used + size > most) return 0;
        const u32 copy = memory + *used;
        for (s32 i = 0; i < size; i++) write<u8>(copy + i, read<u8>(data + i));
        index[0] = 0;
        bool failed = false;
        while (s32(*index) < header[6]) {
            const u32 head = memory + *used + offsets[*index];
            const s16 samples = loadSamples(head, data + offsets[total + *index], firstBank[0] + *index);
            if (samples < 0) {
                failed = true;
                break;
            }
            const u32 bank = banks + (s16(firstBank[0]) + *index) * 28;
            write<u32>(bank + 8, head);
            write<u32>(bank + 12, sizeOfItem(offsets, *index, total, size));
            if (shared) write<u16>(0x801bfbd4, firstBank[0]);
            write<u16>(bank, kind);
            write<u16>(bank + 2, samples);
            write<u32>(bank + 4, read<u32>(notes + *index * 4));
            const u32 sequence = offsets[heads + *index];
            write<u32>(bank + 16, sequence ? copy + sequence : 0);
            write<u32>(bank + 24, sequence ? sizeOfItem(offsets, *index + heads, total, size) : 0);
            index[0] = *index + 1;
        }
        if (failed) continue;
        firstBank[0] = firstBank[0] + *index;
        used[0] = *used + size;
        return 1;
    }
    return 0;
}

}  // namespace

s32 game::loadBanks(u32 file, u32 notes, s16 kind, u32 banks, u32 memory) { return load<0x19000>(file, notes, kind, banks, memory); }

namespace {

// Has no room at all.
s32 loadBanksBroken(u32 file, u32 notes, s16 kind, u32 banks, u32 memory) { return load<0>(file, notes, kind, banks, memory); }

}  // namespace

PORT(0x8012ee60, loadBanks, loadBanksBroken)
