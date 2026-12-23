#include "ported.h"
#include "registry.h"

// 8018e694  u32 readByBytes(u32 archive, u32 to)
//
// Reads a file and waits for it, in the kind of archive that knows sizes to the byte. Looks it up as findBytes (8018e788h) does: by the halfword at +112 in the table at +84, 8 bytes for each from +8 on, whose three halfwords go to the words at +104 and +108 and the halfword at +114, and if the last isn't 0 the word at +108 is one less. Then readFound (8018e564h), whose result it returns.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 last>
u32 readIt(u32 archive, u32 to) {
    const u32 file = read<u32>(archive + 84) + 8 + read<u16>(archive + 112) * 8;
    Ref<u32> count(archive + 108);
    Ref<u16> rest(archive + 114);
    write<u32>(archive + 104, read<u16>(file));
    count = read<u16>(file + 2);
    rest = read<u16>(file + 4);
    if (rest) count -= last;
    return call<u32>(0x8018e564, archive, to);
}

u32 readByBytes(u32 archive, u32 to) { return readIt<1>(archive, to); }

// Counts the last one as a full one.
u32 readByBytesBroken(u32 archive, u32 to) { return readIt<0>(archive, to); }

}  // namespace

PORT(0x8018e694, readByBytes, readByBytesBroken)
