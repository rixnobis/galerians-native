#include "ported.h"
#include "registry.h"

// 8013a5a4  void setBlending(Model* model, u32 on, u32 rate)
//
// Makes an actor blend with what is behind it, or not any more. The halfword at +6ch becomes the first of the two or twice the second. Then, for each part but the first, as many as the halfword at +1398h says, the library's 8018a9c8h gets the address of its shapes, at +4 of the part, the lowest bit of that halfword and the rest: it sets whether they blend, and how, in all primitives that are ready.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void blend(u32 model, u32 on, u32 rate) {
    write<u16>(model + 0x6c, on | rate << 1);
    for (s16 i = first; i < read<s16>(model + 0x1398); i++) {
        const s16 how = read<s16>(model + 0x6c);
        call(0x8018a9c8, model + 136 + i * 244 + 4, how & 1, how >> 1);
    }
}

void setBlending(u32 model, u32 on, u32 rate) { blend<1>(model, on, rate); }

// Leaves out a part.
void setBlendingBroken(u32 model, u32 on, u32 rate) { blend<2>(model, on, rate); }

}  // namespace

PORT(0x8013a5a4, setBlending, setBlendingBroken)
