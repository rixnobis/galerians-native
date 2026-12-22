#include "keypad.h"
#include "registry.h"

// 8011de5c  void addDigits(s16 x, s16 y, const char* text)
//
// Makes a sprite for every character of a text of digits, from the one at the address in the word at 801ad6d0h on, which moves on by the 20 bytes of each: at x and y, x going up by 11, 11 by 12 texels, from column code modulo 10 and row code / 10 of the picture, code being the character less 48 in 8 bits. The palette is 31104.
// The colour, and the rest of the primitive, is there already (prepareKeypad, 8011e624h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 height>
void add(s32 x, s32 y, Ptr<u8> text) {
    const Keypad keypad = c_keypad;
    for (; *text; ++text, x += 11) {
        const u32 sprite = keypad.nextDigit();
        const u8 code = *text - 48;
        write<u16>(sprite + 14, 31104);
        write<u16>(sprite + 8, x);
        write<u16>(sprite + 10, y);
        write<u8>(sprite + 12, code % 10 * 11);
        write<u8>(sprite + 13, code / 10 * height);
        write<u16>(sprite + 16, 11);
        write<u16>(sprite + 18, height);
        write<u32>(keypad.base + 0x510, sprite + 20);
    }
}

}  // namespace

void game::addDigits(s32 x, s32 y, Ptr<u8> text) { add<12>(x, y, text); }

namespace {

// Has them 11 high.
void addDigitsBroken(s32 x, s32 y, Ptr<u8> text) { add<11>(x, y, text); }

}  // namespace

PORT(0x8011de5c, addDigits, addDigitsBroken)
