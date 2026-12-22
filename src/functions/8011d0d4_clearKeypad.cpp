#include "keypad.h"
#include "registry.h"

// 8011d0d4  void clearKeypad()
//
// Puts the keypad back to nothing typed: the cursor at column 0 of row 0, the number -1, no digits, and all eight of them 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 number>
void clear() {
    const Keypad keypad = c_keypad;
    write<u16>(keypad.base + 0x4a0, 0);
    write<u16>(keypad.base + 0x4a2, 0);
    write<s32>(keypad.base + 0x4a4, number);
    write<u16>(keypad.base + 0x4a8, 0);
    write<u16>(keypad.base + 0x4f0, 0);
    for (s32 i = 0; i < 8; i++) write<u16>(keypad.digits().address() + i * 2, 0);
}

}  // namespace

void game::clearKeypad() { clear<-1>(); }

namespace {

void clearKeypadBroken() { clear<0>(); }

}  // namespace

PORT(0x8011d0d4, clearKeypad, clearKeypadBroken)
