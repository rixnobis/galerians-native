#include "ported.h"
#include "registry.h"

// 801909f0  void endStream(u32 stream)
//
// Ends a stream like closeStream (8019087ch), for the one that has already said that it is at work, closeSounds (80190528h).
// Takes it out of the list of streams (takeOut, 80190d1ch). If its list of pieces, at +8, has 1 in the first word and bit 0 of the word at +20 is set, that it plays, stopRequest (8018f2f0h) has it end. The lowest two bits of that word become 0. The word at +32 becomes -1, free, and unless it is the one at 801ebde8h, for when all others are taken, the word at 801acb48h, how many there are, is one less.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 flags>
void end(u32 stream) {
    call(0x80190d1c, stream);
    Ref<u32> how(stream + 20);
    if (read<u32>(read<u32>(stream + 8)) == 1 && how & 1) call(0x8018f2f0);
    how &= ~flags;
    if (stream != 0x801ebde8) Ref<u32>(0x801acb48) -= 1;
    write<s32>(stream + 32, -1);
}

void endStream(u32 stream) { end<3>(stream); }

// Leaves the second bit.
void endStreamBroken(u32 stream) { end<1>(stream); }

}  // namespace

PORT(0x801909f0, endStream, endStreamBroken)
