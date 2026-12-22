#include "keypad.h"
#include "registry.h"

// 8011dd08  void queueDigits()
//
// Queues the sprites addDigits (8011de5ch) made for this frame, in entry 7 of the ordering table, one in front of the other, and the primitive for their page, by the first halfword at 801ad680h, in front of all. Then the digits of the next frame go to the other of the two buffers: the halfword at 801ad6d4h changes from 0 to 1 or back, and
// the word at 801ad6d0h is where the fifth sprite of that one is.
// Which buffer the sprites are in is that halfword, but for the page it is the number of the frame buffer, the word at 801e258ch.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void queue() {
    const Keypad keypad = c_keypad;
    const u32 at = (orderingTable() + 7).address(), end = keypad.nextDigit();
    for (u32 sprite = keypad.sprite(first, s16(keypad.digitsOf())); sprite != end; sprite += 20) link(sprite, at);
    const u32 mode = keypad.mode(4);
    library::setDrawMode(mode, 0, 0, keypad.picture(1)[0], 0);
    link(mode, at);
    const u16 other = 1 - keypad.digitsOf();
    write<u16>(keypad.base + 0x514, other);
    write<u32>(keypad.base + 0x510, keypad.sprite(first, s16(other)));
}

}  // namespace

void game::queueDigits() { queue<4>(); }

namespace {

// Starts with the small picture.
void queueDigitsBroken() { queue<3>(); }

}  // namespace

PORT(0x8011dd08, queueDigits, queueDigitsBroken)
