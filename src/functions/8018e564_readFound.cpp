#include "ported.h"
#include "registry.h"

// 8018e564  u32 readFound(u32 archive, u32 to)
//
// Reads the file that was looked up last and waits for it. Its full sectors are in the word at +108 of the archive, and how many bytes there are behind them in the halfword at +114. Where it goes is the second argument, or, if that is 0, memory from the heap (801855b4h) for exactly that much, and if there is none the result is 0.
// readOn (8018e1f4h) reads the full sectors, if there are any, and then, if there are bytes behind them, one more to the stack, from where the BIOS copies them (8018ea20h). Returns where it is.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 more>
u32 readIt(u32 archive, u32 to) {
    const Ref<u32> sectors(archive + 108);
    const Ref<u16> rest(archive + 114);
    if (!to) to = library::allocate(sectors * 2048 + rest);
    if (!to) return 0;
    if (sectors) call(0x8018e1f4, archive, to, u32(sectors));
    if (rest) {
        const Stack sector(2048);
        call(0x8018e1f4, archive, sector.address(), 1);
        call(0x8018ea20, sector.address(), to + sectors * 2048, rest + more);
    }
    return to;
}

u32 readFound(u32 archive, u32 to) { return readIt<0>(archive, to); }

// One byte too many.
u32 readFoundBroken(u32 archive, u32 to) { return readIt<1>(archive, to); }

}  // namespace

PORT(0x8018e564, readFound, readFoundBroken)
