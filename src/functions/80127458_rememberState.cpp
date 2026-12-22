#include "ported.h"
#include "registry.h"

// 80127458  void rememberState(const Scene* scene)
//
// Copies what the player has at the moment to 801af2b2h, and says so:
//   801af2b2h  his health, the halfword at +1824h
//   801af2b4h, 2b6h, 2b8h  the halfwords at +664h, +666h and +668h of the scene
//   801af2bch  the word at +66ch, which drug is in use
//   801af2c0h  the halfword at +68ch, his level
//   801af2c4h, 2c8h  the words at +690h and +694h
//   801af2d0h  twelve halfwords from +7f8h on
//   801af2f0h  the lower halves of seven words from +670h on, what is left of each drug
// and the halfword at 801af300h becomes 1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 drugs>
void remember(u32 scene) {
    write<u16>(0x801af300, 1);
    write<u16>(0x801af2b2, read<u16>(c_actors.address() + 0x1824));
    for (u32 k = 0; k < 6; k += 2) write<u16>(0x801af2b4 + k, read<u16>(scene + 0x664 + k));
    write<u32>(0x801af2bc, read<u32>(scene + 0x66c));
    write<u16>(0x801af2c0, read<u16>(scene + 0x68c));
    write<u32>(0x801af2c4, read<u32>(scene + 0x690));
    write<u32>(0x801af2c8, read<u32>(scene + 0x694));
    for (u32 i = 0; i < 12; i++) write<u16>(0x801af2d0 + i * 2, read<u16>(scene + 0x7f8 + i * 2));
    for (u32 i = 0; i < drugs; i++) write<u16>(0x801af2f0 + i * 2, read<u16>(scene + 0x670 + i * 4));
}

void rememberState(u32 scene) { remember<7>(scene); }

// One drug less.
void rememberStateBroken(u32 scene) { remember<6>(scene); }

}  // namespace

PORT(0x80127458, rememberState, rememberStateBroken)
