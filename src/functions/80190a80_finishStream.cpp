#include "ported.h"
#include "registry.h"

// 80190a80  void finishStream(u32 stream)
//
// What happens when a stream (openStream, 80190658h) has come to its end. If its list, whose address is at +8, has 1 in the first word, and bit 0 of the word at +20 is set, stopRequest (8018f2f0h). The lowest two bits of that word become 0, and the others from before that count here.
// With bit 12 it begins again: the word at +24 becomes the one at 801acb40h, and if the list has 1 in its first word it is played like in playStream (80190748h): the word at +28 becomes 0 unless bit 13 is set, the one at +20 the bits in 5f00h and the lowest two, then setOwnVolume (8018f454h) with the signed halfword at +40, and playRequest (8018f358h) with the piece of the list by the signed halfword at +38:
// its first word, the second plus the one at +28 of the stream, and the third less the word at 801acb44h. Without bit 12, but with bit 11, endStream (801909f0h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 kept>
void finish(u32 stream) {
    Ref<u32> flags(stream + 20), played(stream + 28);
    const u32 list = read<u32>(stream + 8);
    const bool isPiece = read<u32>(list) == 1;
    if (isPiece && flags & 1) call(0x8018f2f0);
    const u32 before = flags;
    flags = before & ~3;
    if (before & 0x1000) {
        write<u32>(stream + 24, read<u32>(0x801acb40));
        if (!isPiece) return;
        if (!(before & 0x2000)) played = 0;
        const Ptr<u32> piece = Ptr<u32>(read<u32>(list + 12)) + read<s16>(stream + 38) * 3;
        flags = (before & kept) | 3;
        call(0x8018f454, read<s16>(stream + 40));
        call(0x8018f358, u32(piece[0]), piece[1] + played, piece[2] - read<u32>(0x801acb44));
    } else if (before & 0x800) {
        call(0x801909f0, stream);
    }
}

void finishStream(u32 stream) { finish<0x5f00>(stream); }

// Keeps a bit more.
void finishStreamBroken(u32 stream) { finish<0x7f00>(stream); }

}  // namespace

PORT(0x80190a80, finishStream, finishStreamBroken)
