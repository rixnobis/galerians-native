#include "keypad.h"
#include "registry.h"

// 8011d8a8  void queueCursor(unused, Keypad* keypad)
//
// Draws a frame around the key the cursor is at, by the column and the row in the halfwords at +4a0h and +4a2h: four lines, 20 bytes each, of the eight at +400h, 80 for each frame buffer, in entry 7 of the ordering table. They go from grey, 128 for all three, to red, (255, 0, 0): down the left side, right along the bottom,
// down the right side and right along the top.
// Column 0 of row 2 is the tall key at (214, 112), 20 by 41. The others are at (79 + 27 * column, 107 + 26 * row), 21 by 21.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 red>
void queue(Keypad keypad) {
    const Box box = keypad.column() == 0 && keypad.row() == 2 ? c_tallKey : keyBox(keypad.column(), keypad.row());
    const s16 right = box.x + box.width, bottom = box.y + box.height;
    const s16 lines[4][4] = {{box.x, box.y, box.x, bottom}, {box.x, bottom, right, bottom}, {right, box.y, right, bottom}, {box.x, box.y, right, box.y}};
    const u32 at = (orderingTable() + 7).address();
    u32 line = keypad.base + 0x400 + Keypad::buffer() * 80;
    for (const auto& ends : lines) {
        for (u32 end = 0; end < 2; end++) {
            write<u16>(line + 8 + end * 8, ends[end * 2]);
            write<u16>(line + 10 + end * 8, ends[end * 2 + 1]);
        }
        for (u32 i = 4; i < 7; i++) write<u8>(line + i, 128);
        write<u8>(line + 12, red);
        write<u8>(line + 13, 0);
        write<u8>(line + 14, 0);
        link(line, at);
        line += 20;
    }
}

}  // namespace

void game::queueCursor(u32, u32 keypad) { queue<255>({{keypad}}); }

namespace {

// A darker red.
void queueCursorBroken(u32, u32 keypad) { queue<128>({{keypad}}); }

}  // namespace

PORT(0x8011d8a8, queueCursor, queueCursorBroken)
