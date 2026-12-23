#include "ported.h"
#include "registry.h"

// 80190bd0  u32 endIfFrom(u32 stream, u32 list)
//
// Ends a stream with endStream (801909f0h) if it is from a list, the word at +8 being that. closeSounds (80190528h) has it called for all streams. Returns 1, to go on with the next.
//
// Side effects: that.

using namespace game;

namespace {

template <u32 result>
u32 end(u32 stream, u32 list) {
    if (read<u32>(stream + 8) == list) call(0x801909f0, stream);
    return result;
}

u32 endIfFrom(u32 stream, u32 list) { return end<1>(stream, list); }

// Doesn't go on.
u32 endIfFromBroken(u32 stream, u32 list) { return end<0>(stream, list); }

}  // namespace

PORT(0x80190bd0, endIfFrom, endIfFromBroken)
