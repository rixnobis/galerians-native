#include "ported.h"
#include "registry.h"

// 80190984  s32 lengthOfStream(u32 stream)
//
// How many frames a stream (openStream, 80190658h) takes: the third word of the piece of the list with the number in the signed halfword at +38, 12 bytes at the address at +12 of the list, less the second, are its sectors, 150 a second, and that times 60 divided by 150, toward zero, is the result. When the list, at +8, doesn't have 1 in the first word it is 1.
//
// Side effects: none.

using namespace game;

namespace {

template <s32 sectors>
s32 length(u32 stream) {
    const u32 list = read<u32>(stream + 8);
    if (read<u32>(list) != 1) return 1;
    const Ptr<u32> piece = Ptr<u32>(read<u32>(list + 12)) + read<s16>(stream + 38) * 3;
    return s32((piece[2] - piece[1]) * 60) / sectors;
}

s32 lengthOfStream(u32 stream) { return length<150>(stream); }

// At single speed.
s32 lengthOfStreamBroken(u32 stream) { return length<75>(stream); }

}  // namespace

PORT(0x80190984, lengthOfStream, lengthOfStreamBroken)
