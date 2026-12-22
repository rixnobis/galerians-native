#include "ported.h"
#include "registry.h"

// 8012ed4c  void closeBanks()
//
// Puts the sound back to having no banks: the next voice of the ring (see playNote, 8012fe14h) to 15, the halfword at 80191e88h, how many banks there are, and the word at 80191e8ch, how much memory they take, to 0,
// the halfword at 801bfa10h to -1. Then the library's SsVabClose for the sample banks 0 to 14, open or not, and clearBank (8012eddch) for the 15 records at 801bfa30h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void close() {
    write<u16>(0x801bf7e8, 15);
    write<u16>(0x80191e88, 0);
    write<u32>(0x80191e8c, 0);
    write<u16>(0x801bfa10, 0xffff);
    for (s32 i = 0; i < 15; i++) library::vabClose(i);
    for (s32 i = 0; i < count; i++) clearBank(Ptr<Bank>(0x801bfa30 + i * 28));
}

}  // namespace

void game::closeBanks() { close<15>(); }

namespace {

// Leaves the last record.
void closeBanksBroken() { close<14>(); }

}  // namespace

PORT(0x8012ed4c, closeBanks, closeBanksBroken)
