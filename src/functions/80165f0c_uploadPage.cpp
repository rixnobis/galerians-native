#include "ported.h"
#include "registry.h"

// 80165f0c  u16 uploadPage(const void* pixels, int mode, int blend, int x, int y, int width, int height)
//
// The library's LoadTPage, with the result cut to 16 bits.
//
// Side effects: that one's.

using namespace game;

namespace {

}  // namespace

u32 game::uploadPage(u32 pixels, s32 mode, s32 blend, s32 x, s32 y, s32 width, s32 height) { return library::loadPage(pixels, mode, blend, x, y, width, height) & 0xffff; }

namespace {

// Has width and height the other way round.
u32 uploadPageBroken(u32 pixels, s32 mode, s32 blend, s32 x, s32 y, s32 width, s32 height) { return library::loadPage(pixels, mode, blend, x, y, height, width) & 0xffff; }

}  // namespace

PORT(0x80165f0c, uploadPage, uploadPageBroken)
