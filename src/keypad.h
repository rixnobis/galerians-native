// The screen for typing a code into a lock: ten keys in two rows of five, and a tall one beside them.
#pragma once

#include "ported.h"

namespace game {

// 801ad1c0h. For each of the two frame buffers there are 16 sprites of 20 bytes, and 16 primitives of 12 that say which texture page to use: 0 and 1 for the background, 2 for the key that is pressed, 3 for the small picture,
// and from 4 on for the digits.
struct Keypad : View {
    FIELD(s16, column, 0x4a0)
    FIELD(s16, row, 0x4a2)
    FIELD(s32, number, 0x4a4)     // what has been typed, or -1
    FIELD(u16, typed, 0x4a8)      // the count below, again
    FIELD(s16, count, 0x4f0)
    FIELD_ARRAY(u16, digits, 0x500)
    FIELD(u32, nextDigit, 0x510)  // the sprite after the last digit
    FIELD(u16, digitsOf, 0x514)   // which of the two buffers those are being made for

    static u32 buffer() { return read<u32>(0x801e258c); }
    u32 sprite(s32 which, u32 of = buffer()) const { return base + of * 320 + which * 20; }
    u32 mode(s32 which) const { return base + 0x280 + buffer() * 192 + which * 12; }
    // What uploadPictureAsIs tells about the four pictures: page, x, y, width and height, and three more.
    Ptr<s16> picture(s32 which) const { return Ptr<s16>(base + 0x4b0 + which * 16); }
};

constexpr Keypad c_keypad{{0x801ad1c0}};

// 8011df4ch, 8011dfa8h, 8011de5ch
s16 keyAtCursor();
void wrapCursor();
void addDigits(s32 x, s32 y, Ptr<u8> text);
// And the rest of what goes on there.
void clearKeypad();
void prepareKeypad(u32 keypad);
void uploadKeypad();
void queueCursor(u32, u32 keypad);
void queueSmallPicture(u32, u32 keypad);
void typeKey(s16 key);
void queuePressedKey(s16 key);
void queueKeypad(u32, u32 keypad);
void queueDigits();
void addNumber(u32, u32 keypad);
s32 operateKeypad();

struct Box {
    s16 x, y, width, height;
};

// The tall key is 20 by 41. The others are 21 by 21, 27 and 26 apart.
constexpr Box c_tallKey{214, 112, 20, 41};
inline Box keyBox(s32 column, s32 row) { return {s16(column * 27 + 79), s16(row * 26 + 107), 21, 21}; }

inline void setSprite(u32 sprite, Box where, u8 u, u8 v, u16 palette) {
    write<u16>(sprite + 14, palette);
    write<u16>(sprite + 8, where.x);
    write<u16>(sprite + 10, where.y);
    write<u8>(sprite + 12, u);
    write<u8>(sprite + 13, v);
    write<u16>(sprite + 16, where.width);
    write<u16>(sprite + 18, where.height);
    for (u32 i = 4; i < 7; i++) write<u8>(sprite + i, 128);
}

// The sprite first and then its mode, which so comes before it.
inline void queueSprite(u32 sprite, u32 mode, u16 page, s32 entry) {
    const u32 at = (orderingTable() + entry).address();
    link(sprite, at);
    library::setDrawMode(mode, 0, 0, page, 0);
    link(mode, at);
}

}  // namespace game
