#include "keypad.h"
#include "registry.h"

// 8011e2a8  void typeKey(s16 key)
//
// What a key does to the number typed into the keypad, the word at 801ad664h, which is -1 when there is none, and to its digits, up to eight halfwords at 801ad6c0h with their count at 801ad6b0h.
//   89, delete      the number loses its last digit: divided by ten, without a sign, and -1 when it was 0 or -1. The count goes down by one, not under 0. After the last digit of one that isn't 0 the number so is 0 and not -1
//   a first key     with a negative number that becomes the key, and the key the digit behind the others by the count, which goes up by one, but not over 8
//   further keys    only with fewer than eight digits: ten times the number plus the key, and the key becomes the next digit
// In the end the count goes to the halfword at 801ad668h as well. A loop at the start that counts to 7 and does nothing is left out.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 most>
void type(s16 key) {
    const Keypad keypad = c_keypad;
    const Ref<s32> number = keypad.number();
    const s16 count = keypad.count();
    s16 after = count;
    if (key == 89) {
        write<s32>(number.address(), number == 0 || number == -1 ? -1 : s32(u32(number) / 10));
        after = count > 0 ? count - 1 : 0;
    } else if (number < 0) {
        write<s32>(number.address(), key);
        write<u16>(keypad.digits().address() + count * 2, key);
        after = count < most ? count + 1 : most;
    } else if (count < most) {
        write<u32>(number.address(), u32(number) * 10 + key);
        write<u16>(keypad.digits().address() + count * 2, key);
        after = count + 1;
    }
    write<s16>(keypad.base + 0x4f0, after);
    write<s16>(keypad.base + 0x4a8, after);
}

}  // namespace

void game::typeKey(s16 key) { type<8>(key); }

namespace {

// Takes seven.
void typeKeyBroken(s16 key) { type<7>(key); }

}  // namespace

PORT(0x8011e2a8, typeKey, typeKeyBroken)
