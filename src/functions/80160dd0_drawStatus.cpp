#include "ported.h"
#include "registry.h"

// 80160dd0  void drawStatus(int charge, int hidden, int flickers, int dimmed)
//
// Updates the status display in a corner of the screen and hangs it on the ordering table. It only changes what can change in GPU primitives that are set up elsewhere; there are two copies of each, and the word at
// 801e258ch says which. Nothing at all happens when hidden isn't zero.
// Parts that dim take colour 48 and entry 5 of the table when dimmed isn't zero, and 128 and entry 4 otherwise; the others always go on entry 4. In the order they are linked:
//   801cb4c0h  40 bytes  dims. A piece of 44 by 12 of a texture, at 128, 48 + 12 n, n being the word at +66ch of the scene at 801af308h: the name of the drug in use, I suppose
//   801cbff8h  three bars of 36 bytes per copy, shaded quadrilaterals from x 274 on, at y 43 to 46 and 10 further down each. They move to entry 5 too but keep their colour. The widths go up to 35:
//       0  the signed halfword at +66ah, * 35 / 200, at least 1; none for zero or less. Its colour, one of five at 80193950h, depends on the player's halfword at +1824h: number 1 over 100, number 0 or 4 from 51 to 100,
//          by the copy, and up to 50 number 3, but number 0 one frame in 15
//       1  the halfword at +664h, * 35 / 100. Its colour is number 0 of the ones at 80193964h, or alternates with number 1 when it is 100 and the halfword at +668h is zero
//       2  the word at +670h + 4 n, like bar 0. Its colour is number n of the ones at 8019393ch, and white one frame in 15 when the word is under 51
//   801cbf98h  40 bytes  dims
//   801cb560h  40 bytes  colour 128, or when the halfword at 80193920h isn't zero 32 and 160 in turn
//   801cb7c8h  up to 40 pieces of 24 bytes per copy, one for each 5 of charge. One more set starts every 200: a piece has the colour of its set, at 80193928h, and the ones not reached yet that of the set
//              before. With flickers not zero, in the second copy, channels of 160 or more go down by 160. When the halfword at 801af970h is 1 instead, all of them alternate between the two colours at 80193964h
//   801cb7b0h  12 bytes  as it is
//   801cc0d0h  40 bytes  colour 48, but 128 when dimmed. A piece of 23 by 12 of a texture at 184, 49 + 12 (m - 1), m being the halfword at +68ch of the scene
// The counter for one frame in 15 is the halfword at 8019394ch, which goes from 0 to 29.
//
// Side effects: the primitives, the two entries, the counter. Returns nothing.

using namespace game;

namespace {

void setColour(u32 corner, u32 colour) {
    for (u32 i = 0; i < 3; i++) write<u8>(corner + 4 + i, read<u8>(colour + i));
}

void setGrey(u32 corner, u8 shade) {
    for (u32 i = 0; i < 3; i++) write<u8>(corner + 4 + i, shade);
}

void setTexture(u32 quad, u8 left, u8 top, u8 right, u8 bottom) {
    for (u32 i = 0; i < 4; i++) {
        write<u8>(quad + 12 + i * 8, i & 1 ? right : left);
        write<u8>(quad + 13 + i * 8, i & 2 ? bottom : top);
    }
}

s32 atLeast1(s32 value) {
    if (value <= 0) return 0;
    const s16 width = value * 35 / 200;
    return width > 0 ? width : 1;
}

template <s32 perSet>
void draw(s32 charge, s32 hidden, s32 flickers, s32 dimmed) {
    if (hidden) return;
    const u32 scene = c_scene.address();
    const u32 copy = read<u32>(0x801e258c);
    const u32 table = orderingTable().address();
    const u32 front = table + 16, dimmable = dimmed ? table + 20 : front;
    const u8 shade = dimmed ? 48 : 128;
    const s32 drug = read<s32>(scene + 0x66c);

    const u32 name = 0x801cb4c0 + copy * 40;
    setTexture(name, 128, drug * 12 + 48, 172, drug * 12 + 60);
    setGrey(name, shade);
    link(name, dimmable);

    const Ptr<s16> counter{0x8019394c};
    *counter += 1;
    if (*counter == 30) *counter = 0;
    const bool blinks = *counter % 15 == 0;
    for (u32 i = 0; i < 3; i++) {
        const u32 bar = 0x801cbff8 + copy * 36 + i * 72;
        u32 colour = 0;
        s32 width;
        if (i == 0) {
            const s16 health = read<s16>(c_actors.address() + 0x1824);
            const u32 number = health > 100 ? 1 : health > 50 ? (copy ? 4 : 0) : blinks ? 0 : 3;
            colour = 0x80193950 + number * 4;
            width = atLeast1(read<s16>(scene + 0x66a));
        } else if (i == 1) {
            const u16 value = read<u16>(scene + 0x664);
            const bool full = value == 100 && read<u16>(scene + 0x668) == 0;
            colour = 0x80193964 + (full ? s16(copy) : 0) * 4;
            width = value * 35 / 100;
        } else {
            const s32 value = read<s32>(scene + 0x670 + drug * 4);
            if (value > 50 || !blinks) colour = 0x8019393c + drug * 4;
            width = atLeast1(value);
        }
        for (u32 corner = 0; corner < 4; corner++) {
            const u32 at = bar + corner * 8;
            if (colour) {
                setColour(at, colour);
            } else {
                setGrey(at, 255);
            }
            write<u16>(at + 8, 274 + (corner & 1 ? width : 0));
            write<u16>(at + 10, (corner & 2 ? 46 : 43) + i * 10);
        }
        link(bar, dimmable);
    }

    const u32 frame = 0x801cbf98 + copy * 40;
    setGrey(frame, shade);
    link(frame, dimmable);

    const u32 gauge = 0x801cb560 + copy * 40;
    setGrey(gauge, read<u16>(0x80193920) ? (copy ? 160 : 32) : 128);
    link(gauge, front);

    const s32 reached = charge / 5, set = reached / 40;
    for (s32 i = 0; i < 40 && i < reached; i++) {
        const u32 piece = 0x801cb7c8 + copy * 24 + i * 48;
        if (read<u16>(0x801af970) == 1) {
            setColour(piece, 0x80193964 + copy * 4);
        } else {
            setColour(piece, 0x80193928 + (set * perSet + i < reached ? set : set - 1) * 4);
            for (u32 channel = 4; flickers && copy && channel < 7; channel++) {
                const u8 value = read<u8>(piece + channel);
                if (value >= 160) write<u8>(piece + channel, value - 160);
            }
        }
        link(piece, front);
    }

    link(0x801cb7b0 + copy * 12, front);

    const u32 level = 0x801cc0d0 + copy * 40;
    const s32 row = (read<u16>(scene + 0x68c) - 1) * 12;
    setGrey(level, dimmed ? 128 : 48);
    setTexture(level, 184, row + 49, 207, row + 61);
    link(level, front);
}

}  // namespace

void game::drawStatus(s32 charge, s32 hidden, s32 flickers, s32 dimmed) { draw<40>(charge, hidden, flickers, dimmed); }

namespace {

// Goes to the next colour a piece early.
void drawStatusBroken(s32 charge, s32 hidden, s32 flickers, s32 dimmed) { draw<39>(charge, hidden, flickers, dimmed); }

}  // namespace

PORT(0x80160dd0, drawStatus, drawStatusBroken)
