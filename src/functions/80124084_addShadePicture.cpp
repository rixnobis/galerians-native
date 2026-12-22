#include "ported.h"
#include "registry.h"

// 80124084  s32 addShadePicture(Shade* shade)
//
// Sets up a picture to be drawn in front of the room or somewhere in it, in the rectangles prepareShades (80123a08h) made ready. The shade has the number of the picture in the pack at the address in the word at 80191318h (fileIn, 80165bcch) at +0, and three halfwords at +8 to +0ch, a place.
// Its palette is the halfword for the next number (801ae20ch) in a table at 801912a8h, and is written to +4. With that and 256 colours the picture goes to video memory (uploadPictureAsIs, 80128c0ch), and what that tells about it to 801adc38h.
// Wider than 256 texels it takes two rectangles. For each of the two frames in turn, 360 bytes apart, the next free one of 20 bytes from 801adc98h on, by the count at 801ae20eh, gets the palette, place and size, and its packet, 12 bytes each from 801adf68h on, 216 a frame, the texture page (SetDrawMode), as queueWide (801206e8h) does.
//   The place on the screen is the picture's own, the halfwords at +0ah and +0ch of the information, plus the two at 801adc84h.
//   An x of 320 or more means that the picture is blended, and is 320 too much. Then its colours are read back from video memory once, bit 15 is set in all of them but 0, and they are uploaded again.
// Three more lists have an entry for each rectangle:
//   801ae13ch  a word, the entry of the ordering table: a quarter of the depth, which is 18380 when the three words at +8 are zero, more precisely the word at +8 and the halfword at +0ch, and otherwise that of the point they are, through the matrix the library's 80177c80h makes from those at the addresses in 801eb574h and 801eb560h, the second being the one
//       that changes nothing; 48 more, or 44 when it is below 44
//   801ae184h  two halfwords, the picture's x and y before the changes, 256 more for the second rectangle        801ae1cch  a halfword, 0 for a blended one and else left alone       801ae118h  a halfword, the number
// At the end the count goes up by one for each rectangle and the number by one. Returns 1, or 0 without doing anything when there are 18 rectangles already.
//
// Side effects: those, in the GTE as well.

using namespace game;

namespace {

constexpr u32 c_sprites = 0x801adc98, c_packets = 0x801adf68, c_info = 0x801adc38;

u32 depthOf(u32 shade) {
    if (!read<u32>(shade + 8) && !read<u16>(shade + 12)) return 18380;
    const Stack stack(8);
    for (u32 i = 0; i < 6; i += 2) write<u16>(stack.address() + i, read<u16>(shade + 8 + i));
    library::pushMatrix();
    library::loadMatrix(0);
    call(0x80177c80, read<u32>(0x801eb574), read<u32>(0x801eb560), read<u32>(0x801eb56c));
    library::setRotation(read<u32>(0x801eb56c));
    library::setTranslation(read<u32>(0x801eb56c));
    const u32 depth = library::projectPoint(stack.address(), 0x801ae210, read<u32>(0x801e2594), read<u32>(0x801e2598));
    library::popMatrix();
    return depth < 44 ? 44 : depth + 48;
}

// Makes the colours ones that are blended.
void markColours(u32 palette) {
    const Stack stack(520);
    const Ptr<u16> rectangle{stack.address()}, colours{stack.address() + 8};
    rectangle[0] = (palette & 0x3f) * 16;
    rectangle[1] = palette >> 6;
    rectangle[2] = 256;
    rectangle[3] = 1;
    library::storeImage(rectangle.address(), colours.address());
    library::drawSync(0);
    for (s32 i = 0; i < 256; i++) {
        if (colours[i]) colours[i] = colours[i] | 0x8000;
    }
    upload(rectangle.address(), colours.address());
    library::drawSync(0);
}

template <s32 most>
s32 add(u32 shade) {
    Ref<s16> count{0x801ae20e}, number{0x801ae20c};
    if (count >= most) return 0;
    write<u32>(shade + 4, read<u16>(0x801912a8 + number * 2));
    uploadPictureAsIs(fileIn(read<u32>(0x80191318), read<u32>(shade)), read<u32>(shade + 4), 256, c_info);
    const auto info = [](u32 offset) { return read<s16>(c_info + offset); };
    const s32 width = info(6) * 2, pieces = width > 256 ? 2 : 1;
    const s32 left = info(10), top = info(12);
    for (s32 frame = 0; frame < 2; frame++) {
        const u32 depth = depthOf(shade);
        const bool blended = left >= 320;
        if (blended && frame == 0) markColours(read<u32>(shade + 4));
        for (s32 i = 0; i < pieces; i++) {
            const s32 slot = count + i;
            const u32 sprite = c_sprites + frame * 360 + slot * 20, packet = c_packets + frame * 216 + slot * 12;
            write<u32>(0x801ae13c + slot * 4, depth >> 2);
            write<u16>(sprite + 14, read<u16>(shade + 4));
            library::setDrawMode(packet, 0, 1, library::texturePage(1, 0, info(2) + i * 128, info(4)), 0);
            write<u16>(sprite + 8, left - (blended ? 320 : 0) + i * 256 + read<u16>(0x801adc84));
            write<u16>(sprite + 10, top + read<u16>(0x801adc86));
            write<u16>(0x801ae184 + slot * 4, left + i * 256);
            write<u16>(0x801ae186 + slot * 4, top);
            write<u8>(sprite + 12, info(2) % 64 * 2);
            write<u8>(sprite + 13, info(4));
            write<u16>(sprite + 16, i ? width - 256 : pieces == 2 ? 256 : width);
            write<u16>(sprite + 18, info(8));
            if (blended) {
                write<u16>(0x801ae1cc + slot * 2, 0);
                library::setSemiTrans(sprite, 1);
            }
        }
    }
    for (s32 i = 0; i < pieces; i++) write<u16>(0x801ae118 + (count + i) * 2, number);
    count = count + pieces;
    number = number + 1;
    return 1;
}

}  // namespace

s32 game::addShadePicture(u32 shade) { return add<18>(shade); }

namespace {

// Never finds room.
s32 addShadePictureBroken(u32 shade) { return add<0>(shade); }

}  // namespace

PORT(0x80124084, addShadePicture, addShadePictureBroken)
