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

}  // namespace game
