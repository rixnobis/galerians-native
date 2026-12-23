#include "ported.h"
#include "registry.h"

// 8018ea94  u32 readBytes(u32 reader, u32 to, u32 count)
//
// Copies the next bytes of what a reader reads (openReader, 8018ea30h) to the second argument, by the BIOS (8018ea20h), as many as the third says, or as there are left, the word at +8 less the one at +4. The one at +4 goes on by that, and the one at +20 is how many there were. When there are none both stay, and so what is returned, the word at +20, is from the time before.
//
// Side effects: those.

using namespace game;

namespace {

template <bool always>
u32 readThem(u32 reader, u32 to, u32 count) {
    Ref<u32> at(reader + 4), done(reader + 20);
    const u32 left = read<u32>(reader + 8) - at;
    const u32 part = count < left ? count : left;
    if (part) call(0x8018ea20, read<u32>(reader + 32) + at, to, part);
    if (part || always) {
        done = part;
        at += part;
    }
    return done;
}

u32 readBytes(u32 reader, u32 to, u32 count) { return readThem<false>(reader, to, count); }

// Says 0 when there are none.
u32 readBytesBroken(u32 reader, u32 to, u32 count) { return readThem<true>(reader, to, count); }

}  // namespace

PORT(0x8018ea94, readBytes, readBytesBroken)
