#include "ported.h"
#include "registry.h"

// 801457e4  void placePart(u32, Part* part)
//
// Works out where a part of an actor is, from the matrix on top of the library's stack: moves that by the three words at +0c8h of the part and turns it by the angles at +0c0h, and copies the result, 32 bytes, to +88h of the part. Then the point of the three halfwords at +0b8h,
// in the part's own coordinates, goes through that matrix, and where it ends up goes to the three words at +0a8h.
// The original does the last with the library's macros, SetTransMatrix, SetRotMatrix and RotTrans written out. The port calls the functions of those names. The flags of the calculation go to the address in the word at 801e2594h.
// The first argument isn't used.
//
// Side effects: those, in the GTE as well: the matrix stays there. Returns nothing.

using namespace game;

namespace {

template <u32 from>
void work(u32 part) {
    library::moveMatrix(read<u32>(part + 0xc8), read<u32>(part + 0xcc), read<u32>(part + 0xd0));
    library::turnMatrix(part + 0xc0);
    library::copyMatrix(part + 0x88);
    const u32 matrix = read<u32>(0x801eb560);
    library::setTranslation(matrix);
    library::setRotation(matrix);
    library::rotateAndTranslate(part + from, part + 0xa8, read<u32>(0x801e2594));
}

}  // namespace

void game::placePart(u32, u32 part) { work<0xb8>(part); }

namespace {

// Takes the angles for the point.
void placePartBroken(u32, u32 part) { work<0xc0>(part); }

}  // namespace

PORT(0x801457e4, placePart, placePartBroken)
