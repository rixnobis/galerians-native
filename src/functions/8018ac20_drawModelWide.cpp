#include "sides.h"
#include "registry.h"

// 8018ac20  void drawModelWide(const Model* model, s32 nearer)
//
// Draws the shapes of a model like drawModel (8018b52ch), the four lists each with a function of its own, where the matrix on top of the stack says, but for a screen that is 512 wide, and with 2 instead of 12, so that a depth is shifted right by 12.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <s32 bits>
void draw(Ptr<u32> model, s32 nearer) { sides::drawAll({{0x8018c898, 0x8018c4d8, 0x8018cac8, 0x8018c6b8}, bits, 1, 512, 240}, model, nearer); }

void drawModelWide(Ptr<u32> model, s32 nearer) { draw<2>(model, nearer); }
void drawModelWideBroken(Ptr<u32> model, s32 nearer) { draw<3>(model, nearer); }

}  // namespace

PORT(0x8018ac20, drawModelWide, drawModelWideBroken)
