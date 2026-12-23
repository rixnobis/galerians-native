// What the functions that go through a whole list of points or shapes in the GTE have in common.
#pragma once

#include "gte.h"
#include "ported.h"

namespace mesh {

using namespace guest;

constexpr u32 c_projectThree = 0x280030, c_projectOne = 0x180001, c_facing = 0x1400006, c_depthOfThree = 0x158002d, c_depthOfFour = 0x168002e, c_lightThree = 0x118043f;

// Two words for one of the GTE's three vectors: x and y, and z.
inline void loadPoint(u32 vector, u32 from) {
    gte::setData(vector * 2, read<u32>(from));
    gte::setData(vector * 2 + 1, read<u32>(from + 4));
}

// Puts a primitive in front of the others in an entry of the ordering table. The top byte of its first word is how long it is.
inline void link(u32 primitive, u32 entry, u32 length) {
    const u32 before = read<u32>(entry);
    write<u32>(entry, primitive & 0x00ffffff);
    write<u32>(primitive, before | length);
}

}  // namespace mesh
