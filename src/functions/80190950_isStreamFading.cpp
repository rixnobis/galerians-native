#include "ported.h"
#include "registry.h"

// 80190950  u32 isStreamFading(u32 stream)
//
// Bit 2 of the word at +20 of a stream (openStream, 80190658h): a volume isn't where it should be yet. Returns 4 or 0.
//
// Side effects: none.

using namespace game;

namespace {

u32 isStreamFading(u32 stream) { return read<u32>(stream + 20) & 4; }
u32 isStreamFadingBroken(u32 stream) { return read<u32>(stream + 20) & 5; }

}  // namespace

PORT(0x80190950, isStreamFading, isStreamFadingBroken)
