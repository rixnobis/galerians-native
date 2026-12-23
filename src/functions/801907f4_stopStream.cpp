#include "ported.h"
#include "registry.h"

// 801907f4  u32 stopStream(u32 stream)
//
// Has a stream stop (openStream, 80190658h). With bit 11 of the word at +20, one that nobody keeps, endStream (801909f0h). Otherwise, if its list, at +8, has 1 in the first word and bit 0 at +20 is set, that it plays, stopRequest (8018f2f0h), and the lowest two bits of the word at +20 become 0. The word at 801acb4ch is 1 while this works, and 0 afterwards. Returns 0.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 unkept>
u32 stop(u32 stream) {
    Ref<u32> busy(0x801acb4c), flags(stream + 20);
    const u32 before = flags;
    busy = 1;
    if (before & unkept) {
        call(0x801909f0, stream);
    } else {
        if (read<u32>(read<u32>(stream + 8)) == 1 && before & 1) call(0x8018f2f0);
        flags &= ~3;
    }
    busy = 0;
    return 0;
}

u32 stopStream(u32 stream) { return stop<0x800>(stream); }

// By the bit for those that begin again.
u32 stopStreamBroken(u32 stream) { return stop<0x1000>(stream); }

}  // namespace

PORT(0x801907f4, stopStream, stopStreamBroken)
