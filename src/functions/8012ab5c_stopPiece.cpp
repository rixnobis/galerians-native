#include "ported.h"
#include "registry.h"

// 8012ab5c  void stopPiece(Piece* piece)
//
// The opposite of startPiece (8012aad0h): gives the memory of the animation at +8 back (releaseBlock, 8012c260h), if there is one, and makes that address null.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 left>
void stop(u32 piece) {
    if (const u32 player = read<u32>(piece + 8)) releaseBlock(player, 0, 0, 0);
    write<u32>(piece + 8, left);
}

}  // namespace

void game::stopPiece(u32 piece) { stop<0>(piece); }

namespace {

void stopPieceBroken(u32 piece) { stop<1>(piece); }

}  // namespace

PORT(0x8012ab5c, stopPiece, stopPieceBroken)
