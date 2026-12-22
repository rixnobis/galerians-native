#include "ported.h"
#include "registry.h"

// 8012e980  void useRoom(u8* use, u32* shapes, u32 data)
//
// Takes the data of a room into use: the address goes to 801bf7c0h, where room (8012e858h) reads it, and the first argument gets, from +0ch on, addresses into it and copies of two numbers:
//   +10h  the byte at +1a94h      +14h  the address of +1a98h      +1ch  of +1b60h      +24h  the halfword at +2970h      +34h  the address of +2974h
// The data starts with how many shapes there are, a word, and then has 12 bytes for each, the ones the collision code (80121344h) goes through: the kind at +0 and the address of the shape at +4. In the file that is
// empty, and gets filled in here, with the next one of the array for that kind:
//   kinds 0 and 1   +4b4h, 20 bytes each      kind 2   +0c84h, 24 bytes each      kind 3   +15e4h, 12 bytes each
// A negative kind or one above 3 stays. The second argument gets the number of shapes and the address of the first.
// Last it calls measureRoom (8012e868h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 size>
void useData(u32 use, Ptr<u32> shapes, u32 data) {
    write<u32>(0x801bf7c0, data);
    write<u8>(use + 0x10, read<u8>(data + 0x1a94));
    write<u32>(use + 0x14, data + 0x1a98);
    write<u32>(use + 0x1c, data + 0x1b60);
    write<u32>(use + 0x34, data + 0x2974);
    write<u16>(use + 0x24, read<u16>(data + 0x2970));
    shapes[0] = read<u32>(data);
    u32 boxes = data + 0x4b4, triangles = data + 0xc84, circles = data + 0x15e4;
    for (s32 i = 0; i < s32(shapes[0]); i++) {
        const u32 shape = data + 4 + i * 12;
        switch (read<s32>(shape)) {
            case 0: case 1:
                write<u32>(shape + 4, boxes);
                boxes += 20;
                break;
            case 2:
                write<u32>(shape + 4, triangles);
                triangles += size;
                break;
            case 3:
                write<u32>(shape + 4, circles);
                circles += 12;
                break;
        }
    }
    shapes[1] = data + 4;
    measureRoom();
}

void useRoom(u32 use, Ptr<u32> shapes, u32 data) { useData<24>(use, shapes, data); }

// Has the triangles closer together.
void useRoomBroken(u32 use, Ptr<u32> shapes, u32 data) { useData<20>(use, shapes, data); }

}  // namespace

PORT(0x8012e980, useRoom, useRoomBroken)
