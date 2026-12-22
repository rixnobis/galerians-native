#include "ported.h"
#include "registry.h"

// 80130764  void stopAll()
//
// Stops every sound that is kept track of: as many records of 24 bytes from 801bfbe8h, the ones the stock functions (80130504h) read, as the signed halfword at 801bfc90h says. A record has the
// array of banks at +0, the number of the bank in it at +4, the voice at +8 and a number at +16h, all signed halfwords but the first.
// A bank with no sequence (+10h zero) plays on a voice, and that is keyed off. For one with a sequence, that is stopped and closed, but only if the number at +16h isn't negative.
// Either way the voice becomes -1. The bank's own number of the open sequence, at +14h, stays.
//
// Side effects: those halfwords, and what the library does. Returns nothing.

using namespace game;

namespace {

template <bool closes>
void stop() {
    for (s32 i = 0; i < read<s16>(0x801bfc90); i++) {
        const u32 record = 0x801bfbe8 + i * 24;
        const u32 bank = read<u32>(record) + read<s16>(record + 4) * 28;
        if (!read<u32>(bank + 0x10)) {
            library::keyOffV(read<s16>(record + 8));
        } else if (read<s16>(record + 0x16) >= 0) {
            library::seqStop(read<s16>(bank + 0x14));
            if (closes) library::seqClose(read<s16>(bank + 0x14));
        }
        write<u16>(record + 8, 0xffff);
    }
}

}  // namespace

void game::stopAll() { stop<true>(); }

namespace {

// Leaves the sequences open.
void stopAllBroken() { stop<false>(); }

}  // namespace

PORT(0x80130764, stopAll, stopAllBroken)
