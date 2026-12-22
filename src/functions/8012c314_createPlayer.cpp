#include "ported.h"
#include "registry.h"

// 8012c314  Player* createPlayer(Sequence* sequence, s16 index, u32 leftover, u32 leftover)
//
// Makes the player loadStep (8012c284h) works on: 28 bytes from forward1 (8016571ch), which so is an allocation, with
//   +00h  a word, 0             +06h  the index of the step          +08h, +0ah  the first two halfwords of the step, from the 24 byte records at sequence+0ch
//   +0ch  four bytes, 128 128 128 0: a colour that changes nothing    +10h  the sequence      +18h  the word at sequence+14h
// and the rest, +04h and +14h, from loadStep. Returns it. An allocation that fails isn't looked at.
// forward1 passes four arguments on and gets the index and two leftover ones after the size.
//
// Side effects: the block, and the allocation.

using namespace game;

namespace {

template <s32 colour>
u32 create(u32 sequence, s16 index, u32 c, u32 d) {
    const u32 player = forward1(28, u32(s32(index)), c, d);
    write<u16>(player + 6, index);
    write<u32>(player + 0x10, sequence);
    write<u32>(player, 0);
    for (s32 i = 0; i < 3; i++) write<u8>(player + 0xc + i, colour);
    write<u8>(player + 0xf, 0);
    const u32 step = read<u32>(sequence + 0xc) + index * 24;
    write<u16>(player + 8, read<u16>(step));
    write<u16>(player + 0xa, read<u16>(step + 2));
    write<u32>(player + 0x18, read<u32>(sequence + 0x14));
    loadStep(Ptr<Player>(player));
    return player;
}

}  // namespace

u32 game::createPlayer(u32 sequence, s16 index, u32 c, u32 d) { return create<128>(sequence, index, c, d); }

namespace {

// Starts it black.
u32 createPlayerBroken(u32 sequence, s16 index, u32 c, u32 d) { return create<0>(sequence, index, c, d); }

}  // namespace

PORT(0x8012c314, createPlayer, createPlayerBroken)
