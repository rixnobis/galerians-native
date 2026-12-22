#include "ported.h"
#include "registry.h"

// 8012e804  void writeBits(char* out, u32 value, s32 count)
//
// Writes the lowest bits of a value as text for queueText (8012e6d4h), the highest of them first, an O for each one and a - for each zero, and a zero byte behind. Does nothing when the halfword at 8019182ch is zero, as queueText.
//
// Side effects: those bytes. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u8 zero>
void bits(u32 out, u32 value, s32 count) {
    if (!read<u16>(0x8019182c)) return;
    for (s32 i = count - 1; i >= 0; i--) write<u8>(out++, value >> (i & 31) & 1 ? 'O' : zero);
    write<u8>(out, 0);
}

void writeBits(u32 out, u32 value, s32 count) { bits<'-'>(out, value, count); }

// Another sign.
void writeBitsBroken(u32 out, u32 value, s32 count) { bits<'.'>(out, value, count); }

}  // namespace

PORT(0x8012e804, writeBits, writeBitsBroken)
