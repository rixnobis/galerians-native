#include "ported.h"
#include "registry.h"

// 8012e6d4  void queueText(u16 x, u16 y, const u8* text, u16 palette)
//
// Puts a line of text in the queue flushQueue (8012e584h) draws, a slot of 20 bytes for each letter, 8 by 8 on the screen, one beside the other: the place at +8, the palette at +0eh and the size at +10h. The letters are in a picture 16 to a row, from the space on: across it is at 8 times the low four bits of the byte, and down at 8 times the high four, less 16.
// Does nothing when the halfword at 8019182ch is zero.
// When the queue has no slot left the letter is written all the same, behind its end, where the other queue begins or, for the second one, 801bf7c0h; but it isn't counted, and that ends the text.
//
// Side effects: the slots and the word at 801bc8dch, where the next one is. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u16 width>
void queue(u16 x, u16 y, u32 text, u16 palette) {
    if (!read<u16>(0x8019182c)) return;
    const Ref<u32> next{0x801bc8dc};
    for (; const u8 letter = read<u8>(text); text++) {
        const u32 slot = next;
        write<u16>(slot + 14, palette);
        write<u16>(slot + 8, x);
        write<u16>(slot + 10, y);
        write<u8>(slot + 12, letter % 16 * 8);
        write<u8>(slot + 13, letter / 16 * 8 - 16);
        write<u16>(slot + 16, 8);
        write<u16>(slot + 18, 8);
        x += width;
        if (slot >= 0x801bc8e0 + (read<s16>(0x8019182e) + 1) * 6000) return;
        write<u32>(next.address(), slot + 20);
    }
}

void queueText(u16 x, u16 y, u32 text, u16 palette) { queue<8>(x, y, text, palette); }

// Further apart.
void queueTextBroken(u16 x, u16 y, u32 text, u16 palette) { queue<9>(x, y, text, palette); }

}  // namespace

PORT(0x8012e6d4, queueText, queueTextBroken)
