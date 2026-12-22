#include "ported.h"
#include "registry.h"

// 80162394  void prepareMap(Scene* scene, s32 number)
//
// Gets the map ready that drawMap (8016296ch) draws. The file, of the archive at 801ace30h, is the word at that number in the list at 8019396ch, or 28 in room 3, the signed halfword at +4 of the scene, as long as testBit (80128600h) says that bit 18 isn't set. It is read (loadMeanwhile, 8011c2a4h) to the address in the word at 80191318h: a picture
// in the format TIM with 256 colours, which the library's OpenTIM and ReadTIM find the parts of. Its colours are to go to (0, 504), which is written into the file, and the pixels are uploaded (80165eech), then the colours. The palette is copied to 801cb5b0h, 256 bytes of it, so 128 colours.
// The rectangle of the pixels is copied to 801cbff0h, with the width doubled, so in texels, and the height divided by how many floors there are one above the other: 2 for number 3, 3 for number 5 and 6 for number 8. That of the colours goes to 801cbfe8h.
// The edges at 801cc128h, x, y, width and height, are all of the picture at (16, 24) when bit 24 of the scene's word at +0ae8h is set, and otherwise nothing, in the middle of it.
// Then the two quadrilaterals at 801cb510h, 40 bytes each: textured (8017d380h), half transparent, their colour used and 128. All four corners are the same point, (16 + the width in the file, 24 + half the height in the file), which without floors is the middle. drawMap changes them. Page GetTPage(1, 0, x, y), palette GetClut.
// ReadTIM puts its five words on the stack.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 usual>
void prepare(u32 scene, s32 number) {
    const bool early = read<s16>(scene + 4) == 3 && !testBit(Ptr<Bits>(scene), 18);
    loadMeanwhile(0x801ace30, early ? 28 : read<u32>(0x8019396c + number * 4), read<u32>(0x80191318));
    library::openTim(read<u32>(0x80191318));
    const Stack stack(24);
    const Tim tim{{stack.address()}};
    library::readTim(tim.base);
    write<u16>(tim.coloursAt(), 0);
    write<u16>(tim.coloursAt() + 2, 504);
    upload(tim.pixelsAt(), tim.pixels());
    upload(tim.coloursAt(), tim.colours());

    const auto copy = [](u32 to, u32 from, u32 size) {
        for (u32 i = 0; i < size; i++) write<u8>(to + i, read<u8>(from + i));
    };
    copy(0x801cb5b0, tim.colours(), 256);
    copy(0x801cbff0, tim.pixelsAt(), 8);
    const Ptr<s16> size{0x801cbff4}, edges{0x801cc128};
    size[0] = size[0] * 2;
    const s32 floors = number == 3 ? 2 : number == 5 ? 3 : number == 8 ? 6 : 1;
    size[1] = size[1] / floors;
    copy(0x801cbfe8, tim.coloursAt(), 8);
    const bool open = read<u32>(scene + 0xae8) & 0x1000000;
    edges[0] = 16 + (open ? 0 : size[0] / 2);
    edges[1] = 24 + (open ? 0 : size[1] / 2);
    edges[2] = open ? s16(size[0]) : 0;
    edges[3] = open ? s16(size[1]) : 0;

    for (u32 quad = 0x801cb510; quad < 0x801cb510 + 80; quad += 40) {
        library::setTexturedQuad(quad);
        library::setSemiTrans(quad, 1);
        library::setShadeTexture(quad, 0);
        for (s32 i = 4; i < 7; i++) write<u8>(quad + i, usual);
        const Ptr<s16> at{tim.pixelsAt()}, colours{tim.coloursAt()};
        for (u32 corner = 8; corner < 40; corner += 8) {
            write<u16>(quad + corner, at[2] + 16);
            write<u16>(quad + corner + 2, at[3] / 2 + 24);
        }
        write<u16>(quad + 22, library::texturePage(1, 0, at[0], at[1]));
        write<u16>(quad + 14, library::paletteAt(colours[0], colours[1]));
    }
}

}  // namespace

void game::prepareMap(u32 scene, s32 number) { prepare<128>(scene, number); }

namespace {

// A bit darker.
void prepareMapBroken(u32 scene, s32 number) { prepare<127>(scene, number); }

}  // namespace

PORT(0x80162394, prepareMap, prepareMapBroken)
