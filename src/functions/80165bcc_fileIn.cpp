#include "ported.h"
#include "registry.h"

// 80165bcc  void* fileIn(void* pack, s32 number)
//
// Finds a file in a pack of them: 8 bytes for each from the start on, whose second word is how far from the start of the pack it is.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 field>
u32 find(u32 pack, s32 number) { return pack + read<u32>(pack + number * 8 + field); }

}  // namespace

u32 game::fileIn(u32 pack, s32 number) { return find<4>(pack, number); }

namespace {

// Takes the first word.
u32 fileInBroken(u32 pack, s32 number) { return find<0>(pack, number); }

}  // namespace

PORT(0x80165bcc, fileIn, fileInBroken)
