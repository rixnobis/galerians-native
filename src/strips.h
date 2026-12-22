// Lines made of pieces, each 128 wide in the room and drawn as a quadrilateral of 40 bytes: lightning, I take it, by how it is made. The pieces have one of four pictures, 32 by 16 texels, side by side from (0, 128) on, with palette 32197.
#pragma once

#include "effects.h"

namespace game {

inline void setPiece(u32 piece, u16 page, bool blends, s32 picture) {
    write<u8>(piece + 3, 9);
    write<u8>(piece + 7, 44);
    library::setSemiTrans(piece, blends);
    write<u16>(piece + 22, page);
    write<u16>(piece + 14, 32197);
    for (u32 k = 0; k < 4; k++) {
        write<u8>(piece + 12 + k * 8, picture * 32 + (k & 1 ? 31 : 0));
        write<u8>(piece + 13 + k * 8, k & 2 ? 143 : 128);
    }
}

// From one point of the line to the next, three halfwords each, with room for 48 bytes to work in: the corners are 64 to both sides along x. The picture lies along the line. Returns the entry of the ordering table for it.
inline s32 placePiece(u32 piece, u32 from, u32 to, u32 room) {
    for (u32 k = 0; k < 4; k++) {
        const u32 end = k & 2 ? to : from;
        setPoint(room + k * 8, read<u16>(end) + (k & 1 ? 64 : -64), read<u16>(end + 2), read<u16>(end + 4));
    }
    const u32 out = room + 32;
    const s32 depth = library::projectSquare(room, room + 8, room + 16, room + 24, out, out + 4, out + 8, out + 12, read<u32>(0x801e2594), read<u32>(0x801e2598));
    constexpr u32 corners[4] = {8, 24, 16, 32};
    for (u32 k = 0; k < 4; k++) write<u32>(piece + corners[k], read<u32>(out + k * 4));
    return quarterAtLeast12(depth) + 1;
}

// The matrix for what is in the room's own coordinates: the view with one that changes nothing.
inline void useViewOfRoom() {
    library::loadMatrix(0);
    const Ref<u32> result{0x801eb56c};
    call(0x80177c80, read<u32>(0x801eb574), read<u32>(0x801eb560), u32(result));
    library::setRotation(result);
    library::setTranslation(result);
}

// The player is hit when he is nearer than that on the floor to a point of three halfwords, unless he lies there, is held or dead: 23 is the kind of the hit, its direction where the actor looks who it comes from. Needs room for 16 bytes. Returns whether he was.
inline bool strike(u32 point, u32 by, s32 near, u32 room) {
    const Actor player = c_actors[0];
    const u16 state = player.state();
    if (state == 24 || state == 20 || state == 21) return false;
    for (u32 k = 0; k < 3; k++) write<s32>(room + k * 4, read<s16>(point + k * 2));
    if (distance(Ptr<s32>(player.base + 0x218), Ptr<s32>(room), Ptr<s32>(room + 12)) >= near) return false;
    write<u16>(player.base + 0x1770, 2);
    write<u16>(player.base + 0x1772, read<u16>(by + 0x1814));
    write<u8>(player.base + 0x1758, 23);
    write<u16>(player.base + 0x1774, read<u16>(by));
    write<u16>(player.base + 0x1776, read<u16>(by + 0x72));
    return true;
}

}  // namespace game
