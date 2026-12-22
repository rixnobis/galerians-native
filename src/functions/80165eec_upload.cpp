#include "ported.h"
#include "registry.h"

// 80165eec  s32 upload(const Rectangle* where, const void* pixels)
//
// The library's LoadImage, and nothing else.
//
// Side effects: that one's. Returns what it returns.

using namespace game;

namespace {

}  // namespace

s32 game::upload(u32 where, u32 pixels) { return library::loadImage(where, pixels); }

namespace {

// Uploads from the next word on.
s32 uploadBroken(u32 where, u32 pixels) { return library::loadImage(where, pixels + 4); }

}  // namespace

PORT(0x80165eec, upload, uploadBroken)
