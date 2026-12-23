#include "sides.h"
#include "registry.h"

// 8018afa0  void drawModelWideBoth(const Model* model, s32 nearer)
//
// Draws the shapes of a model like drawModel (8018b52ch), the four lists each with a function of its own, where the matrix on top of the stack says, but with the functions that draw what is seen from behind, too (8018d098h, 8018ccf8h, 8018d2b8h and 8018cec8h), for a screen that is 512 wide, and with 1 instead of 12, so that a depth is shifted right by 13.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <s32 bits>
void draw(Ptr<u32> model, s32 nearer) { sides::drawAll({{0x8018d098, 0x8018ccf8, 0x8018d2b8, 0x8018cec8}, bits, 1, 512, 240}, model, nearer); }

void drawModelWideBoth(Ptr<u32> model, s32 nearer) { draw<1>(model, nearer); }
void drawModelWideBothBroken(Ptr<u32> model, s32 nearer) { draw<2>(model, nearer); }

}  // namespace

PORT(0x8018afa0, drawModelWideBoth, drawModelWideBothBroken)
