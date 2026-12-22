#include "ported.h"
#include "registry.h"

// 80130434  void silence()
//
// Turns down everything that plays: for each of the seven records of 24 bytes at 801bfbe8h the two volumes at +18 and +20 become 0, and unless the number of its bank, the signed halfword at +4, is negative, the library is told so. A bank whose word at +10h is zero
// (a record of 28 bytes at 801bfa30h, see playBank, 8012fa98h) plays notes, and it is the voice at +8 that is turned down; otherwise it is the sequence at +14h of the bank.
//
// Side effects: those, and what the library does. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void turnDown() {
    for (s32 i = 0; i < count; i++) {
        const u32 record = (c_stock + i).address();
        const s16 which = read<s16>(record + 4);
        write<u16>(record + 18, 0);
        write<u16>(record + 20, 0);
        if (which < 0) continue;
        const u32 bank = 0x801bfa30 + which * 28;
        if (read<u32>(bank + 0x10)) {
            library::seqSetVolume(read<s16>(bank + 0x14), 0, 0);
        } else {
            library::voiceSetVolume(read<s16>(record + 8), 0, 0);
        }
    }
}

}  // namespace

void game::silence() { turnDown<7>(); }

namespace {

// Leaves the last one.
void silenceBroken() { turnDown<6>(); }

}  // namespace

PORT(0x80130434, silence, silenceBroken)
