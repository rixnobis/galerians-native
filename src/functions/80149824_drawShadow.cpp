#include "ported.h"
#include "registry.h"

// 80149824  void drawShadow(Actor* actor)
//
// Draws a square on the floor under an actor, with a picture on it: a shadow, by its use of the floor's height, though I haven't seen the picture. The primitive is one of 40 bytes from 801cb208h on, two for each actor, by the number at +0 of the actor and that of the frame's buffer (801e258ch).
// Its colour is grey: 128, or, when the byte at +18h of the actor is below the one at 801c7a80h, 128 times the first by the second, and then its page of texture is set too, to the one at (640, 0) with 4 bits a dot, that is subtracted from what is there, by GetTPage(0, 2, 640, 0).
// It is at the actor's x (+218h) and z (+220h) and at the height at +180ch, a fraction of 4096ths. The corners, four times three halfwords and a gap, are at 80193230h. RotAverage4 puts them on the screen, at +8, +10h, +18h and +20h of the primitive, and the entry of the ordering table is the one behind
// quarterAtLeast12 (801496f0h) of the depth it returns.
// The matrix on top of the library's stack is replaced for that, and restored. RotAverage4 also gets the addresses of two words on the stack for what isn't needed.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

template <s32 behind>
void draw(u32 actor) {
    const u32 primitive = 0x801cb208 + read<u32>(0x801e258c) * 40 + read<s16>(actor) * 80;
    const u8 level = read<u8>(actor + 0x18), full = read<u8>(0x801c7a80);
    u8 grey = 128;
    if (level < full) {
        write<u16>(primitive + 22, library::texturePage(0, 2, 640, 0));
        grey = divide(read<u8>(actor + 0x18) << 7, read<u8>(0x801c7a80));
    }
    for (u32 i = 4; i < 7; i++) write<u8>(primitive + i, grey);
    library::pushMatrix();
    library::loadMatrix(0);
    library::moveMatrix(read<u32>(actor + 0x218), read<s32>(actor + 0x180c) >> 12, read<u32>(actor + 0x220));
    combineMatrices();
    const u32 corners = 0x80193230;
    const Stack stack(8);
    const s32 depth = library::projectSquare(corners, corners + 8, corners + 16, corners + 24, primitive + 8, primitive + 16, primitive + 24, primitive + 32, stack.address(), stack.address() + 4);
    const s32 entry = quarterAtLeast12(depth) + behind;
    library::addPrim(drawnBuffer().table() + entry * 4, primitive);
    library::popMatrix();
}

}  // namespace

void game::drawShadow(u32 actor) { draw<1>(actor); }

namespace {

// One entry nearer.
void drawShadowBroken(u32 actor) { draw<0>(actor); }

}  // namespace

PORT(0x80149824, drawShadow, drawShadowBroken)
