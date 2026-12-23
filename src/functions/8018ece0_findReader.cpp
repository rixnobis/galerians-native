#include "ported.h"
#include "registry.h"

// 8018ece0  u32 findReader()
//
// The first free one of the eight readers from 801eb588h on, 40 bytes each: one with -3 in its first word. When there is none, 8016575ch gets the text at 8011c0e8h, and the result is 0.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 count>
u32 find() {
    for (s32 i = 0; i < count; i++) {
        const u32 reader = 0x801eb588 + i * 40;
        if (read<s32>(reader) == -3) return reader;
    }
    call(0x8016575c, 0x8011c0e8u);
    return 0;
}

u32 findReader() { return find<8>(); }

// Doesn't get to the last one.
u32 findReaderBroken() { return find<7>(); }

}  // namespace

PORT(0x8018ece0, findReader, findReaderBroken)
