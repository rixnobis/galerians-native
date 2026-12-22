#include "ported.h"
#include "registry.h"

// 8012b740  void selectBuffer(int which)
//
// Picks one of the 4800-byte buffers that start at 801aff68h: stores its address at 801aff60h and the address of its end at
// 801aff5ch, and zeroes the word at 801917a0h. The index is not checked. Read as a bump allocator being reset for the new frame, with a count
// at 801917a0h; that part is a guess until the functions that use it are read.
//
// Side effects: those three words. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_buffers = 0x801aff68;
constexpr u32 c_bufferSize = 4800;

}  // namespace

void game::selectBuffer(s32 which) {
    const u32 start = c_buffers + which * c_bufferSize;
    write<u32>(0x801aff5c, start + c_bufferSize);
    write<u32>(0x801aff60, start);
    write<u32>(0x801917a0, 0);
}

namespace {

// Swaps the two pointers.
void selectBufferBroken(s32 which) {
    const u32 start = c_buffers + which * c_bufferSize;
    write<u32>(0x801aff5c, start);
    write<u32>(0x801aff60, start + c_bufferSize);
    write<u32>(0x801917a0, 0);
}

}  // namespace

PORT(0x8012b740, selectBuffer, selectBufferBroken)
