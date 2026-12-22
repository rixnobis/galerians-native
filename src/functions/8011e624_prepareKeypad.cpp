#include "keypad.h"
#include "registry.h"

// 8011e624  void prepareKeypad(Keypad* keypad)
//
// Prepares the primitives of the keypad: all 32 sprites get length 4, code 100, SetShadeTex(1), so the texture as it is, and a colour of 128 for all three, and the eight lines 8017d400h, a line with a colour at each end, and SetShadeTex(1) as well, which for a line means nothing.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 sprites>
void prepare(u32 keypad) {
    for (s32 i = 0; i < sprites; i++) {
        const u32 sprite = keypad + i * 20;
        write<u8>(sprite + 3, 4);
        write<u8>(sprite + 7, 100);
        library::setShadeTexture(sprite, 1);
        for (u32 at = 4; at < 7; at++) write<u8>(sprite + at, 128);
    }
    for (s32 i = 0; i < 8; i++) {
        const u32 line = keypad + 0x400 + i * 20;
        library::setShadedLine(line);
        library::setShadeTexture(line, 1);
    }
}

}  // namespace

void game::prepareKeypad(u32 keypad) { prepare<32>(keypad); }

namespace {

// Forgets the last one.
void prepareKeypadBroken(u32 keypad) { prepare<31>(keypad); }

}  // namespace

PORT(0x8011e624, prepareKeypad, prepareKeypadBroken)
