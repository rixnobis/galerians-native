#include "mesh.h"
#include "registry.h"

// 8018b52c  void drawModel(const Model* model, s32 nearer)
//
// Draws the shapes of a model where the matrix on top of the stack (801eb560h) says. The camera's matrix (801eb574h) is multiplied with that into the one for work (801eb56ch), in the GTE like moveMatrix (801877a4h) does it, and the result is loaded there as rotation and translation.
// The ordering table is at the address in the word at +112 of what the word at 801eb578h points at, and the second argument is by how many entries it is shifted. The first four addresses in a model are of lists of shapes, each beginning with its number of them in a halfword, and a list with some is drawn: the first by drawSquares (8018c898h), the second by drawTriangles (8018c4d8h), the third by drawShadedSquares (8018cac8h) and the fourth by drawShadedTriangles (8018c6b8h).
// All get the list, the table, 12, the number of the buffer in the word at 801e258ch, 1, 320, 240 and 1.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <s32 width>
void draw(Ptr<u32> model, s32 nearer) {
    const Ref<u32> camera(0x801eb574), top(0x801eb560), work(0x801eb56c);
    mesh::compose(camera, top, work);
    mesh::loadNine(0, work);
    mesh::loadPlace(work);
    const u32 table = read<u32>(read<u32>(0x801eb578) + 112) + nearer * 4;
    const u32 kinds[] = {0x8018c898, 0x8018c4d8, 0x8018cac8, 0x8018c6b8};
    for (u32 i = 0; i < 4; i++) {
        if (read<u16>(model[i])) call(kinds[i], u32(model[i]), table, 12, read<u32>(0x801e258c), 1, width, 240, 1);
    }
}

void drawModel(Ptr<u32> model, s32 nearer) { draw<320>(model, nearer); }

// On a screen that is half as wide.
void drawModelBroken(Ptr<u32> model, s32 nearer) { draw<160>(model, nearer); }

}  // namespace

PORT(0x8018b52c, drawModel, drawModelBroken)
