// The screen that shows pages of a picture, with arrows to turn them.
#pragma once

#include "ported.h"

namespace game {

// From 801c14a0h to 801c15ech: what is to be drawn, twice, for the two frame buffers.
struct Projector : View {
    FIELD_ARRAY(u8, window, 0x00)      // 12 bytes each: limits drawing to where the page is
    FIELD_ARRAY(u8, whole, 0x18)       // the same for the whole screen
    FIELD_ARRAY(u8, halves, 0x30)      // 40 each: the left half of a page, and at +50h the right one
    FIELD(s32, entry, 0xd0)            // which one of the ordering table it is all drawn in
    FIELD(u16, step, 0xd8)             // how the brightness of the arrows changes
    FIELD_ARRAY(u8, black, 0xe0)       // 24 each: a black screen
    FIELD_ARRAY(u16, picture, 0x110)   // what uploadPackedPicture tells about a page
    FIELD(u16, brightness, 0x120)
    FIELD(u16, pictureY, 0x122)        // where the picture on a page is, which slides when the page is turned
    // Where a page goes.
    FIELD(u16, height, 0x124)
    FIELD(u16, width, 0x126)
    FIELD(u16, x, 0x128)
    FIELD(u16, y, 0x12a)
    FIELD(u32, pages, 0x12c)           // at +2 the number of the first picture, at +4 how many there are
    // Addresses of the rest, in memory prepareProjector (801386dch) is given.
    FIELD(u32, modes, 0x130)           // 12 each
    FIELD(u32, bottom, 0x134)          // 24 each, as the next two
    FIELD(u32, paper, 0x138)
    FIELD(u32, photo, 0x13c)           // 40 each: the picture on a page
    FIELD(u32, isOpen, 0x140)
    FIELD(u32, file, 0x144)
    FIELD(u32, up, 0x148)              // 52 each, the arrows
    FIELD(u32, down, 0x14c)
};

constexpr Projector c_projector{{0x801c14a0}};
inline s32 frameBuffer() { return read<s32>(0x801e258c); }

// The four corners of a rectangle, for a primitive whose corners are that many bytes apart from +8 on.
inline void setCorners(u32 primitive, u32 apart, u16 left, u16 top, u16 right, u16 bottom) {
    for (u32 i = 0; i < 4; i++) {
        write<u16>(primitive + 8 + i * apart, i & 1 ? right : left);
        write<u16>(primitive + 10 + i * apart, i & 2 ? bottom : top);
    }
}

// The same for its place in the page of texture, which follows.
inline void setTexels(u32 primitive, u32 apart, u8 left, u8 top, u8 right, u8 bottom) {
    for (u32 i = 0; i < 4; i++) {
        write<u8>(primitive + 12 + i * apart, i & 1 ? right : left);
        write<u8>(primitive + 13 + i * apart, i & 2 ? bottom : top);
    }
}

// One grey for a primitive with a colour at each corner.
inline void setGrey(u32 primitive, u8 grey) {
    for (u32 i = 0; i < 4; i++) {
        for (u32 k = 4; k < 7; k++) write<u8>(primitive + i * 12 + k, grey);
    }
}

// Ported functions of it.
void limitPage();
void loadPage(u32 number);
void loadFirstPage(u32 to);
void queuePage(s32 entry, s32 hasPicture);
void queueBlack(s32 entry, s32 how);
void queueArrows(s32 entry, s32 page);
void queuePhoto(s32 entry);
void dimArrows(s32 entry, s32 page);
void dimLastArrows(s32 entry, s32 page);
void prepareProjector(u32 memory);
void openProjector(s32 entry, s32 item);

}  // namespace game
