#include "keypad.h"
#include "registry.h"

// 8011d670  void queueKeypad(unused, Keypad* keypad)
//
// Queues the background of the keypad (801ad1c0h, see keypad.h), a picture of 320 by 240 with 256 colours, as two sprites, because one page of texture is 256 wide: 256 by 240 at (0, 0), from texel (0, 0) of its page, and 64 by 240 at (256, 0), from the page 128 further right in video memory, GetTPage(1, 0, x + 128, y), and
// twice x modulo 64. Both have palette 31040 and no colour of their own, 128. Each gets the primitive that sets its page (8017d4b0h) in front, and all hang in entry 8 of the ordering table.
// The information about the picture is not taken from the argument but from 801ad670h, which is in the one keypad there is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 further>
void queue(Keypad keypad) {
    const Ptr<s16> picture = c_keypad.picture(0);
    const u32 left = keypad.sprite(0), right = keypad.sprite(1);
    setSprite(left, {0, 0, 256, 240}, 0, 0, 31040);
    queueSprite(left, keypad.mode(0), picture[0], 8);
    setSprite(right, {256, 0, 64, 240}, picture[1] % 64 * 2, 0, 31040);
    link(right, (orderingTable() + 8).address());
    const u32 mode = keypad.mode(1);
    library::setDrawMode(mode, 0, 0, library::texturePage(1, 0, picture[1] + further, picture[2]), 0);
    link(mode, (orderingTable() + 8).address());
}

}  // namespace

void game::queueKeypad(u32, u32 keypad) { queue<128>({{keypad}}); }

namespace {

// Looks for the right side one page too early.
void queueKeypadBroken(u32, u32 keypad) { queue<64>({{keypad}}); }

}  // namespace

PORT(0x8011d670, queueKeypad, queueKeypadBroken)
