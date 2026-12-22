#include "ported.h"
#include "registry.h"

// 8011c648  void showFrame()
//
// Ends a frame: finishFrame (80185a7ch), and then the one that was built gets on the screen, by its display and drawing environments and its ordering table, from the entry at +47cch, the last of 4596. While a movie plays, which is when the word at 801929dch is 1, the display is in 24 bits, and that is set in both of
// the two; otherwise it is cleared in this one.
// When the third halfword at 80190df8h is 1 something else is due: 8011c5e0h with the first two of them, DrawSync(0), the third back to 0, and bit 7 of the flags of the scene. No session has called that function, and it stays in the guest.
// Where the environments are is read again after every call, from the word at 801eb578h; the number of the one being built is in the one at 801e258ch.
//
// Side effects: those, and what the library does with the GPU. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void show() {
    library::finishFrame();
    if (read<u32>(0x801929dc) == 1) {
        drawnBuffer().in24Bits() = 1;
        write<u8>(drawnBuffer().base + (1 - read<u32>(0x801e258c)) * 120 + 109, 1);
    } else {
        drawnBuffer().in24Bits() = 0;
    }
    library::putDisplayEnvironment(drawnBuffer().base + 0x5c);
    library::putDrawEnvironment(drawnBuffer().base);
    library::drawTable(drawnBuffer().table() + last);
    const Ptr<s16> due{0x80190df8};
    if (due[2] != 1) return;
    call(0x8011c5e0, s16(due[0]), s16(due[1]));
    library::drawSync(0);
    due[2] = 0;
    (*c_scene).flags() |= 0x80;
}

}  // namespace

void game::showFrame() { show<0x47cc>(); }

namespace {

// Doesn't draw what is at the back.
void showFrameBroken() { show<0x47c8>(); }

}  // namespace

PORT(0x8011c648, showFrame, showFrameBroken)
