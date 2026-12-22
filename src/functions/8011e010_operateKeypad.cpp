#include "keypad.h"
#include "registry.h"

// 8011e010  s32 operateKeypad()
//
// What the pad does at the keypad (801ad1c0h, see keypad.h), asked with isPressed (80165cech). First the cursor, by the buttons in the halfword at 801ac8e0h, only the first of these:
//   action 21      one column to the right. From column 4 it goes to the tall key instead, which is row 2 and column 0, and from the tall key, row 2 or more, to row 0 and column 0
//   action 20      four columns on, which wrapCursor makes one to the left. From column 0 it goes to the tall key, and from there to row 0 and column 4
//   action 18, 19  one row down, not on the tall key
// After a move that isn't to or from the tall key comes wrapCursor (8011dfa8h).
// Then the keys. When none of the actions 18 to 21 is held, by the halfword at 801ac8d8h, and action 16 is in the one at 801ac8dch, sound 2 of the first bank at the address in the word at 801ad6d8h plays (playBank, 8012fa98h), and the result is what keyAtCursor (8011df4ch) says.
// Otherwise, with action 17 there and none of the four held, sound 3, and the result is 89, for delete; but for action 18 the first halfword is looked at here and not the second, a slip, it seems. In all other cases the result is -1.
//
// Side effects: those.

using namespace game;

namespace {

template <s16 farLeft>
s32 operate() {
    const Keypad keypad = c_keypad;
    const auto isIn = [](u32 action, u32 buttons) { return u16(isPressed(action, read<u16>(buttons))) != 0; };
    constexpr u32 held = 0x801ac8d8, pressed = 0x801ac8dc, moves = 0x801ac8e0;
    const auto put = [&](s16 column, s16 row) {
        write<u16>(keypad.base + 0x4a0, column);
        write<u16>(keypad.base + 0x4a2, row);
    };
    const s16 column = keypad.column(), row = keypad.row();
    const bool isTall = row >= 2, toRight = isIn(21, moves);
    if (toRight || isIn(20, moves)) {
        if (isTall) {
            put(toRight ? 0 : farLeft, 0);
        } else if (column == (toRight ? 4 : 0)) {
            put(0, 2);
        } else {
            put(column + (toRight ? 1 : 4), row);
            wrapCursor();
        }
    } else if ((isIn(18, moves) || isIn(19, moves)) && !isTall) {
        put(column, row + 1);
        wrapCursor();
    }
    const bool others = isIn(19, held) || isIn(20, held) || isIn(21, held);
    const auto sound = [](s16 which) { playBank(Ptr<Bank>(read<u32>(0x801ad6d8)), 0, which, -1); };
    if (!others && !isIn(18, held) && isIn(16, pressed)) {
        sound(2);
        return keyAtCursor();
    }
    if (!others && !isIn(18, moves) && isIn(17, pressed)) {
        sound(3);
        return 89;
    }
    return -1;
}

}  // namespace

s32 game::operateKeypad() { return operate<4>(); }

namespace {

// Comes back from the tall key to the column before.
s32 operateKeypadBroken() { return operate<3>(); }

}  // namespace

PORT(0x8011e010, operateKeypad, operateKeypadBroken)
