#include "keypad.h"
#include "registry.h"

// 8011dad8  void addNumber(unused, Keypad* keypad)
//
// Has a sprite made for each digit of the number typed into the keypad: as many as the halfword at +4a8h says, from the halfwords at 801ad6c0h, each written as a text at 801acf20h with the format at 8011a30ch, "%d", and given to addDigits (8011de5ch), 11 apart and at y = 40. The last one is at x = 182, so the number is
// on the right.
// The digits are those of the one keypad there is; only the count is taken from the argument.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 right>
void add(Keypad keypad) {
    const u32 text = 0x801acf20;
    const Ref<s16> count{keypad.base + 0x4a8};
    for (s32 i = 0; i < count; i++) {
        library::format(text, 0x8011a30c, s16(c_keypad.digits()[i]));
        addDigits(s16(right + (i - count) * 11), 40, Ptr<u8>(text));
    }
}

}  // namespace

void game::addNumber(u32, u32 keypad) { add<193>({{keypad}}); }

namespace {

// Has it one to the right.
void addNumberBroken(u32, u32 keypad) { add<194>({{keypad}}); }

}  // namespace

PORT(0x8011dad8, addNumber, addNumberBroken)
