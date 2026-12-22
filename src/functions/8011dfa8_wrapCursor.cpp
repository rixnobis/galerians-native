#include "keypad.h"
#include "registry.h"

// 8011dfa8  void wrapCursor()
//
// Brings the cursor of the keypad back in: the column modulo 5 and the row modulo 2, both with the sign of what they were.
//
// Side effects: the two halfwords. Returns nothing.

using namespace game;

namespace {

template <s32 rows>
void wrap() {
    const Keypad keypad = c_keypad;
    write<s16>(keypad.base + 0x4a2, keypad.row() % rows);
    write<s16>(keypad.base + 0x4a0, keypad.column() % 5);
}

}  // namespace

void game::wrapCursor() { wrap<2>(); }

namespace {

// Has three rows.
void wrapCursorBroken() { wrap<3>(); }

}  // namespace

PORT(0x8011dfa8, wrapCursor, wrapCursorBroken)
