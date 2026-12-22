#include "ported.h"
#include "registry.h"

// 8016296c  void drawMap(Scene* scene)
//
// Draws a picture that shows places by colour: by all it does the map of where the player is, though that is a guess. The signed halfwords at +4 and +0ch of the scene are the part of the game and the room in it. Three things:
//
// The palette, at 801cb5b0h. A value that goes up and down, the halfword at 80193994h, moves on by the one at 80193996h, whose sign changes when the value isn't from 1 to 23 any more. The 64 colours from 16 on stand for the rooms 0 to 31, twice, because only five bits of the number count:
//   the room the player is in: red 3, green the value and blue one more
//   a room whose bit is set in the word at +820h + 8 * part, one that was visited then (colours from 48 on have the same bits; room 31 also when any bit of the word behind it is): 7ffah
//   any other: 0, after chooseRow (80162818h) for it, which has colours of its own to write
// In part 3 there is more, by whether bit 18 (testBit, 80128600h) is set. With room 7 being the player's, twice, or for colour 7 of a visited one, colour 6 becomes 0 and colour 9 8421h when it is; when it isn't, colour 6 becomes 0eac4h, and colour 9 0fffah, or that of the player's room
// with the top bit set. And the visited rooms from 9 to 11 have 0fffah.
// Then the palette goes to video memory, with upload (80165eech), to the rectangle at 801cbfe8h.
//
// The size. The map opens when bit 24 of the flags at +0ae8h, as the word at 8019399ch has it from the last call, was not set the time before that (80193998h) and now is, and closes the other way round; the word at 801939a0h is 1 or 2 for as long as that takes, 11 calls. In each of them the edges, four halfwords
// at 801cc128h, x, y, width and height, move by a 20th of the picture's size on each side, rounded toward zero; the size is in the rectangle at 801cbff0h. With the last one it is all of the picture at (16, 24), and bit 24 is set for sure; or it is nothing, at the middle, and the bit is cleared.
// Both of the words then count as seen already. The byte at 801cc120h counts the calls.
//
// The picture, one textured square of two in turn, 40 bytes each from 801cb510h on, by the buffer being drawn. It is made of floors one above the other in the texture. The corners are those edges, and the texels start at x modulo 64 and y modulo 256 of that rectangle, both with the sign of x and y, and as many heights further down as this says:
//   part 3: 1 in room 15      part 5: 2 in room 4, 1 in rooms 5 to 8      part 8: the number of the room below 4, 4 below 8, and otherwise 5      0 in all other cases
// It goes into entry 4 of the ordering table with AddPrim.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

const Ptr<u16> c_palette{0x801cb5b0};
const Ptr<s16> c_pulse{0x80193994}, c_edges{0x801cc128}, c_picture{0x801cbff0};
const Ptr<u32> c_before{0x80193998}, c_now{0x8019399c}, c_change{0x801939a0};
const Ptr<u8> c_calls{0x801cc120};
constexpr u32 c_shown = 0x01000000;
enum { OPENING = 1, CLOSING = 2 };

void paint(u32 scene, s32 shownColours) {
    const s16 part = read<s16>(scene + 4), room = read<s16>(scene + 12);
    const Ptr<Bits> bits{scene};
    const auto playersColour = [] {
        const u32 value = u16(c_pulse[0]);
        return 3 | (value & 31) << 5 | ((value + 1) & 31) << 10;
    };
    const auto paintDoor = [&](u32 closed) {
        const bool open = testBit(bits, 18);
        c_palette[6] = open ? 0 : 0xeac4;
        c_palette[9] = open ? 0x8421 : closed;
    };
    const u32 low = read<u32>(scene + 0x820 + part * 8), high = read<u32>(scene + 0x824 + part * 8);
    for (s32 i = 0; i < shownColours; i++) {
        const u32 bit = 1u << (i & 31);
        if (((i ^ room) & 31) == 0) {
            c_palette[16 + i] = playersColour();
            if (part == 3 && room == 7) paintDoor(0x8000 | playersColour());
        } else if (low & bit || (s32(bit) < 0 && high)) {
            c_palette[16 + i] = 0x7ffa;
            if (part != 3) continue;
            if (i == 7) paintDoor(0xfffa);
            if (i >= 9 && i < 12) c_palette[16 + i] = 0xfffa;
        } else {
            chooseRow(bits, i);
            c_palette[16 + i] = 0;
        }
    }
}

void resize(u32 scene) {
    const Ptr<u32> flags{scene + 0xae8};
    if (c_change[0] == 0) {
        const bool before = c_before[0], now = c_now[0];
        if (before != now) {
            c_change[0] = now ? OPENING : CLOSING;
            c_calls[0] = 0;
        }
    }
    const u32 change = c_change[0];
    if (change != OPENING && change != CLOSING) return;
    const s32 width = c_picture[2], height = c_picture[3], sign = change == OPENING ? 1 : -1;
    c_edges[0] -= sign * (width / 20);
    c_edges[1] -= sign * (height / 20);
    c_edges[2] += sign * (width / 10);
    c_edges[3] += sign * (height / 10);
    if (c_calls[0] == 10) {
        const bool open = change == OPENING;
        c_edges[0] = open ? 16 : width / 2 + 16;
        c_edges[1] = open ? 24 : height / 2 + 24;
        c_edges[2] = open ? width : 0;
        c_edges[3] = open ? height : 0;
        flags[0] = open ? flags[0] | c_shown : flags[0] & ~c_shown;
        c_before[0] = open ? c_shown : 0;
        c_now[0] = flags[0] & c_shown;
        c_change[0] = 0;
    }
    c_calls[0] += 1;
}

s32 heightsDown(s16 part, s16 room) {
    if (part == 3) return room == 15;
    if (part == 5) return room == 4 ? 2 : room >= 5 && room < 9;
    if (part == 8) return room < 4 ? room : room < 8 ? 4 : 5;
    return 0;
}

template <s32 shownColours>
void draw(u32 scene) {
    c_before[0] = c_now[0];
    c_now[0] = read<u32>(scene + 0xae8) & c_shown;
    c_pulse[0] += c_pulse[1];
    if (u16(c_pulse[0] - 1) >= 23) c_pulse[1] = -c_pulse[1];

    paint(scene, shownColours);
    upload(0x801cbfe8, c_palette.address());
    resize(scene);

    const u32 square = 0x801cb510 + read<u32>(0x801e258c) * 40;
    const s32 u = c_picture[0] % 64, v = c_picture[1] % 256 + c_picture[3] * heightsDown(read<s16>(scene + 4), read<s16>(scene + 12));
    for (s32 i = 0; i < 4; i++) {
        const u32 corner = square + 8 + i * 8;
        const bool right = i & 1, down = i & 2;
        write<u16>(corner, c_edges[0] + (right ? c_edges[2] : 0));
        write<u16>(corner + 2, c_edges[1] + (down ? c_edges[3] : 0));
        write<u8>(corner + 4, u + (right ? c_picture[2] : 0));
        write<u8>(corner + 5, v + (down ? c_picture[3] : 0));
    }
    library::addPrim(drawnBuffer().table() + 16, square);
}

}  // namespace

void game::drawMap(u32 scene) { draw<64>(scene); }

namespace {

// Only the first 32 of the colours.
void drawMapBroken(u32 scene) { draw<32>(scene); }

}  // namespace

PORT(0x8016296c, drawMap, drawMapBroken)
