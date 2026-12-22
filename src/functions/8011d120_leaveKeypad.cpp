#include "ported.h"
#include "registry.h"

// 8011d120  void leaveKeypad(Scene* scene, s16 comesBack)
//
// What comes after the keypad: its pictures took the place of the one for the shadows, which is loaded again (loadShadows, 801499d4h, to the address in the word at 80191318h). When the second argument is 1 the room comes back as well: showZone (80123f14h) with the zone in the byte at +11h of the scene and 0, a fade to 255
// (startFade, 8011cdach, with -1 step and 1), and bit 7 of the word at +0ae8h of the scene is cleared.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 steps>
void leave(u32 scene, s16 comesBack) {
    loadShadows(read<u32>(0x80191318));
    if (comesBack != 1) return;
    showZone(scene, read<u8>(scene + 0x11), 0);
    startFade(255, steps, 1);
    write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) & ~0x80u);
}

}  // namespace

void game::leaveKeypad(u32 scene, s16 comesBack) { leave<-1>(scene, comesBack); }

namespace {

// Doesn't fade.
void leaveKeypadBroken(u32 scene, s16 comesBack) { leave<0>(scene, comesBack); }

}  // namespace

PORT(0x8011d120, leaveKeypad, leaveKeypadBroken)
