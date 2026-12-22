#include "ported.h"
#include "registry.h"

// 8012e868  void measureRoom()
//
// Works out how large the room is, the range placeSound (80130each) takes the volumes from, and puts it in the word at 801bf7c4h: the longest way from the first point of any of the room's boxes to the second point
// of any other, or of the same, by the library's SquareRoot0.
// The boxes are in the room's data, which room() below gives: how many is the halfword at +31ach, and they are 16 bytes each from +31b0h, two points of two words. Without any, or when all
// of them are the same point, the range is 4, which is the least placeSound can divide with.
// The squares are 32 bits and compared without a sign. The last difference stays in the vector the word at 801eb548h points at, at +0 and +8, and the square of the longest is in 801bf7c4h meanwhile.
//
// 8012e858  u32 room()
//
// Returns the word at 801bf7c0h.
//
// Side effects: those. measureRoom returns nothing.

using namespace game;

u32 game::room() { return read<u32>(0x801bf7c0); }

namespace {

// Takes the word after.
u32 roomBroken() { return read<u32>(0x801bf7c4); }

template <bool sameBox>
void measure() {
    const u32 data = room(), boxes = data + 0x31b0;
    const Ref<u32> longest{0x801bf7c4};
    const s16 count = read<s16>(data + 0x31ac);
    write<u32>(longest.address(), 0);
    const Ptr<s32> difference{read<u32>(0x801eb548)};
    for (s32 i = 0; i < count; i++) {
        const u32 x = read<u32>(boxes + i * 16), z = read<u32>(boxes + i * 16 + 4);
        for (s32 j = 0; j < count; j++) {
            const u32 dx = x - read<u32>(boxes + j * 16 + 8), dz = z - read<u32>(boxes + j * 16 + 12);
            difference[0] = dx;
            difference[2] = dz;
            const u32 square = dx * dx + dz * dz;
            if (longest < square && (sameBox || i != j)) write<u32>(longest.address(), square);
        }
    }
    const u32 square = longest;
    write<u32>(longest.address(), square ? library::squareRoot0(square) : 4);
}

}  // namespace

void game::measureRoom() { measure<true>(); }

namespace {

// Leaves out the way across a box itself.
void measureRoomBroken() { measure<false>(); }

}  // namespace

PORT(0x8012e858, room, roomBroken)
PORT(0x8012e868, measureRoom, measureRoomBroken)
