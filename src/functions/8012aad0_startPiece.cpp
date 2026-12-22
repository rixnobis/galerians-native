#include "ported.h"
#include "registry.h"

// 8012aad0  void startPiece(Piece* piece)
//
// Gives a piece of a screen its animation: createPlayer (8012c314h) for the sequence whose address is in the word at 80191468h, at the step in the byte at +4 of the piece, and the address of that goes to +8. The player gets the piece's place, the halfwords at +0 and +2, at +8 and +0ah, its colour, the bytes at +5, +6 and +7, at +0ch, and 1 in its
// first word.
// createPlayer passes two leftover arguments on to an allocation that doesn't look at them; the port has zeros there.
//
// Side effects: those, and the allocation. Returns nothing.

using namespace game;

namespace {

template <u32 running>
void start(u32 piece) {
    const u32 player = createPlayer(read<u32>(0x80191468), read<u8>(piece + 4), 0, 0);
    write<u32>(piece + 8, player);
    write<u16>(player + 8, read<u16>(piece));
    write<u16>(player + 10, read<u16>(piece + 2));
    for (u32 i = 0; i < 3; i++) write<u8>(player + 12 + i, read<u8>(piece + 5 + i));
    write<u32>(player, running);
}

}  // namespace

void game::startPiece(u32 piece) { start<1>(piece); }

namespace {

void startPieceBroken(u32 piece) { start<0>(piece); }

}  // namespace

PORT(0x8012aad0, startPiece, startPieceBroken)
