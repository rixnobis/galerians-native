#include "screens.h"
#include "registry.h"

// 80188024  void setUpScreen()
//
// Sets up the picture, but not the ordering tables. The middle of the screen is half of the words at 80193e30h and 80193e34h, by setMiddle (8018c008h).
// There are two buffers, 120 bytes each at 801ac9b8h. defaultDrawing (8018d4d8h) and defaultShowing (8018d598h) say for each how to draw into it and, 92 bytes behind that, what to show meanwhile, which is the other one. Where they are is in the words at 80193e20h and 80193e24h, across, and 80193e28h and 80193e2ch, down; the width is the one at 80193e30h and the height the one at 80193e3ch.
// Then, in both: the word at 80193e38h is where the picture begins on the screen, the halfword at +102, and the height its height there, at +106. Nothing is drawn while the picture is shown, the byte at +23 being 0, and the background is drawn, 1 at +24.
// ClearImage (80178ea0h) makes the rectangle at 801acab8h black, DrawSync(0) (80178d1ch) waits for it, and 8018669ch gets what root counter 2 says, by GetRCnt (8017e0fch).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 background>
void setUp() {
    call(0x8018c008, read<s32>(0x80193e30) / 2, read<s32>(0x80193e34) / 2);
    screens::setUpBoth(background);
    library::clearImage(0x801acab8, 0, 0, 0);
    library::drawSync(0);
    call(0x8018669c, call<u32>(0x8017e0fc, 0xf2000002u));
}

void setUpScreen() { setUp<1>(); }

// Without a background.
void setUpScreenBroken() { setUp<0>(); }

}  // namespace

PORT(0x80188024, setUpScreen, setUpScreenBroken)
