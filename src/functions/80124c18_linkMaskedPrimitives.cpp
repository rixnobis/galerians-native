#include "game.h"
#include "ported.h"
#include "registry.h"

// 80124c18  void linkMaskedPrimitives(const Masked* place)
//
// Hangs up to 18 pairs of ready-made GPU primitives on the current ordering table. Does nothing when the signed halfword at
// 801adc80h is zero, or when the count, a signed halfword at 801ae20eh, is zero.
// Everything about the pairs is in one block at 801adc98h, with the primitives there twice, for the two frame buffers:
//   +000h  2 x 18 primitives of 20 bytes      +2d0h  2 x 18 primitives of 12 bytes
//   +480h  18 signed halfwords, a bit number  +4a4h  18 words, an ordering table index
// The word at 801e258ch says which of the two copies to use. Pair i is linked when bit number i of the mask for this place is
// set: the masks are the ones setMaskBit changes (801ae1f8h), indexed by the byte at place+11h, and read signed.
// The 20-byte primitive is linked first and the 12-byte one second, so the GPU sees the 12-byte one first.
//
// Side effects: the tags of the linked primitives and the ordering table entries. Copies 8 constant bytes to its stack and never uses
// them. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_block = 0x801adc98;
constexpr u32 c_pairs = 18;

struct Masked : View {
    static constexpr u32 c_size = 0x12;  // at least
    FIELD(u8, mask, 0x11)
};

template <bool modeLast>
void linkAll(Ptr<Masked> place) {
    if (read<s16>(0x801adc80) == 0) return;
    const u32 copy = read<u32>(0x801e258c);
    const u32 maskIndex = (*place).mask();
    const s32 count = read<s16>(0x801ae20e);
    u32 body = c_block + copy * c_pairs * 20;
    u32 mode = c_block + 2 * c_pairs * 20 + copy * c_pairs * 12;
    for (s32 i = 0; i != count; i++, body += 20, mode += 12) {
        const s32 mask = read<s16>(0x801ae1f8 + maskIndex * 2);
        if (!((mask >> (read<s16>(c_block + 0x480 + i * 2) & 31)) & 1)) continue;
        const u32 entry = (game::orderingTable() + read<s32>(c_block + 0x4a4 + i * 4)).address();
        game::link(modeLast ? body : mode, entry);
        game::link(modeLast ? mode : body, entry);
    }
}

}  // namespace

void game::linkMaskedPrimitives(u32 place) { linkAll<true>(Ptr<Masked>(place)); }

namespace {

// Links each pair in the wrong order.
void linkMaskedPrimitivesBroken(u32 place) { linkAll<false>(Ptr<Masked>(place)); }

}  // namespace

PORT(0x80124c18, linkMaskedPrimitives, linkMaskedPrimitivesBroken)
