// What more than one ported function knows about the game.
#pragma once

#include "guest.h"

namespace game {

using namespace guest;

// A GPU primitive in the game's memory starts with a tag: length in the top byte, address of the next in the other three.
constexpr u32 c_addressBits = 0x00ffffff;

// Puts a primitive in front of everything already hanging from an ordering table entry.
inline void link(u32 primitive, u32 entry) {
    write<u32>(primitive, (read<u32>(primitive) & ~c_addressBits) | (read<u32>(entry) & c_addressBits));
    write<u32>(entry, (read<u32>(entry) & ~c_addressBits) | (primitive & c_addressBits));
}

// 801eb578h holds the address of a structure for the frame being drawn, and that one has its ordering table's address at +70h.
inline Ptr<u32> orderingTable() { return Ptr<u32>(read<u32>(read<u32>(0x801eb578) + 0x70)); }

// Collision shapes, in 32-bit coordinates on the floor. What data points at depends on the kind:
//   0  a box the mover stays inside of: x, y, width, height at +0 +4 +8 +0ch, and at +10h one bit per side that can be slid along
//   1  the same box, kept out of
//   2  a triangle kept out of, three points; the edge from the second to the third is the one to slide along
//   3  a circle: centre at +0 +4, radius at +8
struct Shape : View {
    static constexpr u32 c_size = 12;
    FIELD(s32, kind, 0)
    FIELD_PTR(s32, data, 4)
};

enum { BOX_INSIDE_OUT = 0, BOX = 1, TRIANGLE = 2, CIRCLE = 3 };

// Edges count as inside.
inline bool inBox(s32 x, s32 y, Ptr<s32> box) {
    return x >= box[0] && x <= box[0] + box[2] && y >= box[1] && y <= box[1] + box[3];
}

}  // namespace game
