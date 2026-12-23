#include "ported.h"
#include "registry.h"

// 8018e484  u32 startReading(u32 archive, u16 number, u32 to, u32 whenDone)
//
// Starts to read a file of an archive in a task of its own, and returns where it will be, or 0. It is 0 when the archive isn't open, with 0 in the word at +84, and while another file is being read, which bit 4 of the word at 801e2288h says.
// The number goes to the halfword at +112. By the word at +0 findSectors (8018e718h), with 0, or findBytes (8018e788h) looks the file up and says where it goes, and when that is 0 nothing more happens. The fourth argument, what is called when it is there, goes to the word at +92.
// startTask (801851e8h) then gets 8018e830h, 0 for any slot, the archive and the address. The slot goes to the halfword at 801eb580h, and bit 4 of the word at 801e2288h is set.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bit>
u32 start(u32 archive, u16 number, u32 to, u32 whenDone) {
    Ref<u32> state(0x801e2288);
    if (!read<u32>(archive + 84) || state & 0x10) return 0;
    write<u16>(archive + 112, number);
    const u32 where = call<u32>(read<u32>(archive) ? 0x8018e788 : 0x8018e718, archive, to);
    if (!where) return 0;
    write<u32>(archive + 92, whenDone);
    write<u16>(0x801eb580, library::startTask(0x8018e830, 0, archive, where));
    state |= bit;
    return where;
}

u32 startReading(u32 archive, u16 number, u32 to, u32 whenDone) { return start<0x10>(archive, number, to, whenDone); }

// Sets another bit.
u32 startReadingBroken(u32 archive, u16 number, u32 to, u32 whenDone) { return start<0x20>(archive, number, to, whenDone); }

}  // namespace

PORT(0x8018e484, startReading, startReadingBroken)
