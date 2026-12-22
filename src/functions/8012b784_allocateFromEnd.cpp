#include "ported.h"
#include "registry.h"

// 8012b784  void* allocateFromEnd(int size)
//
// Takes size bytes off the end of the buffer selectBuffer (8012b740h) set up: lowers the word at 801aff5ch by size and returns the new
// value, which is the address of the block. Adds one to the word at 801917a0h, so that one is a count of these allocations. Nothing is checked,
// neither against the start of the buffer nor for alignment.
//
// Side effects: those two words.

using namespace game;

u32 game::allocateFromEnd(s32 size) {
    write<u32>(0x801917a0, read<u32>(0x801917a0) + 1);
    const u32 block = read<u32>(0x801aff5c) - size;
    write<u32>(0x801aff5c, block);
    return block;
}

namespace {

// Returns the end of the block instead of its start.
u32 allocateFromEndBroken(s32 size) { return allocateFromEnd(size) + size; }

}  // namespace

PORT(0x8012b784, allocateFromEnd, allocateFromEndBroken)
