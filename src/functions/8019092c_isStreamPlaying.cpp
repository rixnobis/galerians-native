#include "ported.h"
#include "registry.h"

// 8019092c  u32 isStreamPlaying(u32 stream)
//
// Whether a piece of sound from the disc plays: bit 0 of the word at +20, unless bit 1 is set, which says that it has only been asked for.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 asked>
u32 plays(u32 stream) {
    const u32 flags = read<u32>(stream + 20);
    return flags & asked ? 0 : flags & 1;
}

u32 isStreamPlaying(u32 stream) { return plays<2>(stream); }
u32 isStreamPlayingBroken(u32 stream) { return plays<4>(stream); }

}  // namespace

PORT(0x8019092c, isStreamPlaying, isStreamPlayingBroken)
