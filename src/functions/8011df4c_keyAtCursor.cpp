#include "keypad.h"
#include "registry.h"

// 8011df4c  s16 keyAtCursor()
//
// Returns the key the cursor of the keypad is at: column + 5 * row + 1, so 1 to 9, with 0 for 10, and 99 for 11, the tall key, which is column 0 of row 2.
//
// Side effects: none.

using namespace game;

namespace {

template <s16 tall>
s16 keyAt() {
    const Keypad keypad = c_keypad;
    const s16 key = keypad.column() + keypad.row() * 5 + 1;
    return key == 10 ? 0 : key == 11 ? tall : key;
}

}  // namespace

s16 game::keyAtCursor() { return keyAt<99>(); }

namespace {

s16 keyAtCursorBroken() { return keyAt<11>(); }

}  // namespace

PORT(0x8011df4c, keyAtCursor, keyAtCursorBroken)
