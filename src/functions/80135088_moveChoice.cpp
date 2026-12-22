#include "ported.h"
#include "registry.h"

// 80135088  s16 moveChoice(unused, s16 count, s16 forced)
//
// Moves what is chosen in the menu by the buttons, those at 801ac8e0h as isPressed (80165cech) understands them, and returns selectedValue (80135064h). The row in use is the halfword at 801c0108h, 0 to 2, and of each row
// the halfword at 801c00f2h + 8 * row is the chosen place and the 16 bytes at 801c1468h + 16 * row the window (see slideWindows, 80135fcch), with the first and the last place it shows at +0 and +2.
//   action 21   one place on, if there is one: row 0 has count places, the others have too, but at least five
//   action 20   one place back, if there is one. With forced 1 that is done without looking at the buttons, which is for when something was used up
//               When the place is out of what the window shows, first and last move along and so does where the window should be, by 32, with 4 for the part of the way (+8). When forced it is there at once
//               (+6 as well as +4)
//   action 18   the row before, or action 19 the one after, unless one of the other two is pressed: where the three windows should be goes down or up by 32 at +0ah, with 4 at +0eh
// When any of the four is pressed, whether something moved or not, it sets the halfword at 801c0f92h to 1 and plays playSound3 (801311e0h).
//
// Side effects: those.

using namespace game;

namespace {

const u32 ROW = 0x801c0108, WINDOWS = 0x801c1468;

bool pressed(u32 action) { return u16(isPressed(action, read<u16>(0x801ac8e0))) != 0; }
u32 windowInUse() { return WINDOWS + read<s16>(ROW) * 16; }
void add(u32 place, s32 value) { write<u16>(place, read<u16>(place) + value); }

void allWindows(s32 way) {
    for (s32 i = 0; i < 3; i++) {
        add(WINDOWS + i * 16 + 0xa, way);
        write<u16>(WINDOWS + i * 16 + 0xe, 4);
    }
}

template <s32 least>
s16 move(s16 count, s16 forced) {
    const s16 row = read<s16>(ROW);
    const u32 chosen = 0x801c00f0 + row * 8 + 2;
    const s16 places = row == 0 || count > 5 ? count : least;
    bool back = forced == 1;
    if (!back) {
        if (pressed(21) && read<s16>(chosen) < places - 1) {
            add(chosen, 1);
            const u32 window = windowInUse();
            if (read<s16>(window + 2) < read<s16>(chosen)) {
                write<u16>(window + 8, 4);
                add(window + 4, -32);
                add(window, 1);
                add(window + 2, 1);
            }
        } else {
            back = pressed(20) && read<s16>(chosen) > 0;
        }
    }
    if (back) {
        const u32 window = windowInUse();
        add(chosen, -1);
        if (read<s16>(chosen) < read<s16>(window)) {
            add(window, -1);
            add(window + 2, -1);
            add(window + 4, 32);
            if (forced == 1) write<u16>(window + 6, read<u16>(window + 4));
            write<u16>(window + 8, 4);
        }
    }
    if (!pressed(21) && !pressed(20)) {
        if (pressed(18) && read<s16>(ROW) > 0) {
            add(ROW, -1);
            allWindows(32);
        } else if (pressed(19) && read<s16>(ROW) < 2) {
            add(ROW, 1);
            allWindows(-32);
        }
    }
    if (pressed(18) || pressed(19) || pressed(20) || pressed(21)) {
        write<u16>(0x801c0f92, 1);
        playSound3();
    }
    return selectedValue();
}

}  // namespace

s16 game::moveChoice(u32, s16 count, s16 forced) { return move<5>(count, forced); }

namespace {

// Has four places at least.
s16 moveChoiceBroken(u32, s16 count, s16 forced) { return move<4>(count, forced); }

}  // namespace

PORT(0x80135088, moveChoice, moveChoiceBroken)
