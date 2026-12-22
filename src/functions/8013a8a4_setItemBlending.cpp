#include "ported.h"
#include "registry.h"

// 8013a8a4  void setItemBlending(Item* item, u32 on, u32 rate)
//
// setBlending (8013a5a4h) for one of the things drawItem (8013ab8ch) draws: the halfword at +8 becomes the first of the two or twice the second, and then the library's 8018a9c8h sets it in the primitives of all its parts, from the first on, as many as the signed halfword at +996h says. Their shapes are 244 bytes apart from +10h on.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. The sessions 122 and 123 did.

using namespace game;

namespace {

template <s32 first>
void blend(u32 item, u32 on, u32 rate) {
    write<u16>(item + 8, on | rate << 1);
    for (s16 i = first; i < read<s16>(item + 0x996); i++) {
        const s16 how = read<s16>(item + 8);
        call(0x8018a9c8, item + 16 + i * 244, how & 1, how >> 1);
    }
}

void setItemBlending(u32 item, u32 on, u32 rate) { blend<0>(item, on, rate); }

// Leaves out a part.
void setItemBlendingBroken(u32 item, u32 on, u32 rate) { blend<1>(item, on, rate); }

}  // namespace

PORT(0x8013a8a4, setItemBlending, setItemBlendingBroken)
