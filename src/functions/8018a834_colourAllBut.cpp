#include "ported.h"
#include "registry.h"

// 8018a834  void colourAllBut(const u32* entry, u32 colour, s32 which)
//
// Gives all primitives of an entry of the ordering table a colour, the three bytes at +4, but for the one with the number in the third argument, counted from 0, which gets 128, 128, 128. The list ends with one whose length, the top byte of its first word, is 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 plain>
void colour(u32 entry, u32 with, s32 which) {
    const auto behind = [](u32 primitive) { return (read<u32>(primitive) & 0x00ffffff) | 0x80000000; };
    s32 i = 0;
    for (u32 one = behind(entry); read<u8>(one + 3); one = behind(one)) {
        for (u32 k = 0; k < 3; k++) write<u8>(one + 4 + k, i == which ? plain : u8(with >> k * 8));
        i++;
    }
}

void colourAllBut(u32 entry, u32 with, s32 which) { colour<128>(entry, with, which); }
void colourAllButBroken(u32 entry, u32 with, s32 which) { colour<127>(entry, with, which); }

}  // namespace

PORT(0x8018a834, colourAllBut, colourAllButBroken)
