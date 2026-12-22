#include "ported.h"
#include "registry.h"

// 8013a0f8  s32 popPicture()
//
// Takes the last of the entries from a stack, 12 bytes each from 801c16e8h on, as many as the halfword at 801c16e4h says: the count goes down and the first word of the entry goes to the word at 80192f68h. Returns 1, or -1 when there is none.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 size>
s32 pop() {
    const s16 count = read<s16>(0x801c16e4);
    if (count <= 0) return -1;
    write<u16>(0x801c16e4, count - 1);
    write<u32>(0x80192f68, read<u32>(0x801c16e8 + s16(count - 1) * size));
    return 1;
}

}  // namespace

s32 game::popPicture() { return pop<12>(); }

namespace {

s32 popPictureBroken() { return pop<8>(); }

}  // namespace

PORT(0x8013a0f8, popPicture, popPictureBroken)
