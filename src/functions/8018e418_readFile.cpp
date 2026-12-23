#include "ported.h"
#include "registry.h"

// 8018e418  u32 readFile(u32 archive, u16 number, u32 to)
//
// Reads a file of an archive and waits for it. Returns 0 when the archive isn't open, with 0 in the word at +84, and while another file is being read in the background, bit 4 of the word at 801e2288h. Otherwise the number goes to the halfword at +112, and readBySectors (8018e644h), if the first word is 0, or readByBytes (8018e694h) does it, with the third argument, and that result is returned.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 busy>
u32 readIt(u32 archive, u16 number, u32 to) {
    if (!read<u32>(archive + 84) || read<u32>(0x801e2288) & busy) return 0;
    write<u16>(archive + 112, number);
    return call<u32>(read<u32>(archive) ? 0x8018e694 : 0x8018e644, archive, to);
}

u32 readFile(u32 archive, u16 number, u32 to) { return readIt<0x10>(archive, number, to); }

// Looks at another bit.
u32 readFileBroken(u32 archive, u16 number, u32 to) { return readIt<0x20>(archive, number, to); }

}  // namespace

PORT(0x8018e418, readFile, readFileBroken)
