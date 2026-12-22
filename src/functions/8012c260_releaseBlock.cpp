#include "ported.h"
#include "registry.h"

// 8012c260  void releaseBlock(u32 block, u32 b, u32 c, u32 d)
//
// Calls forward2 (8016573ch) unless the first argument is null. Going by its callers and by forward1 (8016571ch), which createPlayer (8012c314h) uses with a size, that frees a block of memory.
// Only the first argument means something; the others go along because forward2 passes four on.
//
// Side effects: those of forward2. Returns nothing: for null it leaves $v0 as it was.

using namespace game;

namespace {

}  // namespace

void game::releaseBlock(u32 block, u32 b, u32 c, u32 d) {
    if (block) forward2(block, b, c, d);
}

namespace {

// Only for null.
void releaseBlockBroken(u32 block, u32 b, u32 c, u32 d) {
    if (!block) forward2(block, b, c, d);
}

}  // namespace

PORT(0x8012c260, releaseBlock, releaseBlockBroken)
