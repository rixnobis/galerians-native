#include "ported.h"
#include "registry.h"

// 80190748  u32 playStream(u32 stream, u32 how)
//
// Begins to play a stream (openStream, 80190658h). The word at 801acb40h is kept in the one at +24. If its list, whose address is at +8, has 1 in its first word, then unless bit 13 of the second argument is set, to go on, the word at +28, how far it was, becomes 0. The one at +20 becomes the second argument without that bit, but with the lowest two set.
// setOwnVolume (8018f454h) gets the signed halfword at +40, and playRequest (8018f358h) what is in the piece of the list with the number in the signed halfword at +38: its first word, the second plus the one at +28 of the stream, and the third less the word at 801acb44h. The word at 801acb4ch is 1 while this works, and 0 afterwards. Returns 0.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 goesOn>
u32 play(u32 stream, u32 how) {
    Ref<u32> busy(0x801acb4c), played(stream + 28);
    write<u32>(stream + 24, read<u32>(0x801acb40));
    const u32 list = read<u32>(stream + 8);
    busy = 1;
    if (read<u32>(list) == 1) {
        if (!(how & goesOn)) played = 0;
        const Ptr<u32> piece = Ptr<u32>(read<u32>(list + 12)) + read<s16>(stream + 38) * 3;
        write<u32>(stream + 20, (how & ~0x2000) | 3);
        call(0x8018f454, read<s16>(stream + 40));
        call(0x8018f358, u32(piece[0]), piece[1] + played, piece[2] - read<u32>(0x801acb44));
    }
    busy = 0;
    return 0;
}

u32 playStream(u32 stream, u32 how) { return play<0x2000>(stream, how); }

// Goes by another bit.
u32 playStreamBroken(u32 stream, u32 how) { return play<0x1000>(stream, how); }

}  // namespace

PORT(0x80190748, playStream, playStreamBroken)
