#include "ported.h"
#include "registry.h"

// 8012a864  void drawYesNo(YesNo* box, s16 x, s16 y)
//
// Draws a question with two answers: its text, the group of parts (drawParts, 8012c4f0h) whose address is at +5ch, if there is one, which is moved to (x, y) and shown, and a line under the answer that is chosen: from x on, 26 long, when the signed halfword at +56h is 1, and otherwise from x + 35 on, 20 long, both at y + 13.
// The line is yellow at both ends, one of two in turn, 40 bytes each from the start of the structure on, and its x is kept at +50h. All of it goes into entry 3 of the ordering table.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 below>
void draw(u32 box, u32 x, u32 y) {
    const u32 line = box + read<u32>(0x801e258c) * 40, entry = drawnBuffer().table() + 12;
    if (const u32 text = read<u32>(box + 0x5c)) {
        write<u16>(text + 8, x);
        write<u16>(text + 10, y);
        write<u32>(text, 1);
        drawParts(text, entry);
    }
    const bool first = read<s16>(box + 0x56) == 1;
    const u16 left = first ? x : x + 35;
    write<u16>(box + 0x50, left);
    write<u16>(line + 8, left);
    write<u16>(line + 10, y + below);
    write<u16>(line + 16, left + (first ? 26 : 20));
    write<u16>(line + 18, y + below);
    for (u32 end = line + 4; end <= line + 12; end += 8) {
        write<u8>(end, 255);
        write<u8>(end + 1, 255);
        write<u8>(end + 2, 0);
    }
    link(line, entry);
}

}  // namespace

void game::drawYesNo(u32 box, u32 x, u32 y) { draw<13>(box, x, y); }

namespace {

void drawYesNoBroken(u32 box, u32 x, u32 y) { draw<12>(box, x, y); }

}  // namespace

PORT(0x8012a864, drawYesNo, drawYesNoBroken)
