#include "boot.h"
#include "registry.h"

// 80127554  void recallState(Scene* scene)
//
// Gives the player back what rememberState (80127458h) kept at 801af2b2h, for beginning this part of the game again. First, by the part, the word at +0 of the scene, some of what happened in it is taken back: clearBitIn (80127f20h) for bits of the group of the part, and halfwords of the scene.
//   0   bits 36 and 38; 100 to +8dch, 280 to +8e0h
//   1   bit 65; 330 to +990h, 20 to +9a4h and +9a8h
//   2   when the halfword at +0ch, the place, is 4, bit 46; 270 to +0a10h, 30 to +0a00h and +0a04h. Else bit 85; 400 to +0a0ch
//   3   in place 4, 500 to +0a4ch. Else bits 37, 38 and 39, and the three words at 801fb408h, which is in what the overlay has, are zeroed
// The health goes to the player's halfword at +1824h and to +86ch of the scene, and the rest to where it was: the halfwords +664h and +666h now, and +668h and what comes after it later.
// All sounds are stopped (stopAll, 80130764h). Except for part 2 in place 4, the sound is started from the beginning: 80165364h, which is empty, the library's 80168300h and 8016a990h, startSound (8012eba0h), closeBanks (8012ed4ch), and at last loadPlayersSounds (80131224h) with zeroes.
// In the end resetPanels (80134cc4h) and resetPanelsToo (8013543ch).
//
// Side effects: those. Returns nothing. Whether anything was kept, the halfword at 801af300h, isn't looked at.
//
// No session has called it.

using namespace game;

namespace {

template <u32 drugs>
void recall(u32 scene) {
    const auto set = [&](u32 offset, u16 value) { write<u16>(scene + offset, value); };
    const bool isPlace4 = read<s16>(scene + 0xc) == 4;
    bool restarts = true;
    switch (read<u32>(scene)) {
        case 0:
            clearBitIn(scene, 36, 0);
            clearBitIn(scene, 38, 0);
            set(0x8dc, 100);
            set(0x8e0, 280);
            break;
        case 1:
            clearBitIn(scene, 65, 1);
            set(0x990, 330);
            set(0x9a4, 20);
            set(0x9a8, 20);
            break;
        case 2:
            if (isPlace4) {
                restarts = false;
                clearBitIn(scene, 46, 2);
                set(0xa10, 270);
                set(0xa00, 30);
                set(0xa04, 30);
            } else {
                clearBitIn(scene, 85, 2);
                set(0xa0c, 400);
            }
            break;
        case 3:
            if (isPlace4) {
                set(0xa4c, 500);
            } else {
                for (s16 number = 37; number < 40; number++) clearBitIn(scene, number, 3);
                for (u32 i = 0; i < 3; i++) write<u32>(0x801fb408 + i * 4, 0);
            }
            break;
    }
    const u16 health = read<u16>(0x801af2b2);
    write<u16>(c_actors.address() + 0x1824, health);
    set(0x86c, health);
    set(0x664, read<u16>(0x801af2b4));
    set(0x666, read<u16>(0x801af2b6));
    stopAll();
    if (restarts) {
        call(0x80168300);
        call(0x8016a990);
        startSound();
        closeBanks();
    }
    set(0x668, read<u16>(0x801af2b8));
    if (restarts) loadPlayersSounds(scene, 0, 0, 0);
    write<u32>(scene + 0x66c, read<u32>(0x801af2bc));
    set(0x68c, read<u16>(0x801af2c0));
    write<u32>(scene + 0x690, read<u32>(0x801af2c4));
    write<u32>(scene + 0x694, read<u32>(0x801af2c8));
    for (u32 i = 0; i < 12; i++) set(0x7f8 + i * 2, read<u16>(0x801af2d0 + i * 2));
    for (u32 i = 0; i < drugs; i++) write<s32>(scene + 0x670 + i * 4, read<s16>(0x801af2f0 + i * 2));
    resetPanels();
    resetPanelsToo();
}

void recallState(u32 scene) { recall<7>(scene); }

// One drug less.
void recallStateBroken(u32 scene) { recall<6>(scene); }

}  // namespace

PORT(0x80127554, recallState, recallStateBroken)
