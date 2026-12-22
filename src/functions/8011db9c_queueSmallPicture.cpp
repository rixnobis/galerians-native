#include "keypad.h"
#include "registry.h"

// 8011db9c  void queueSmallPicture(unused, Keypad* keypad)
//
// Queues the fourth picture of the keypad at (24, 180), as large as it is: four times its width in video memory, since it has 16 colours, from texel 4 * (x modulo 64) and the low byte of y, with palette 31232. It is sprite 3, and hangs in entry 6 of the ordering table with the primitive for its page in front.
// What it shows can't be seen from here. The information about it is at 801ad6a0h, whatever the argument is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 x>
void queue(Keypad keypad) {
    const Ptr<s16> picture = c_keypad.picture(3);
    setSprite(keypad.sprite(3), {x, 180, s16(picture[3] * 4), picture[4]}, picture[1] % 64 * 4, picture[2], 31232);
    queueSprite(keypad.sprite(3), keypad.mode(3), picture[0], 6);
}

}  // namespace

void game::queueSmallPicture(u32, u32 keypad) { queue<24>({{keypad}}); }

namespace {

void queueSmallPictureBroken(u32, u32 keypad) { queue<25>({{keypad}}); }

}  // namespace

PORT(0x8011db9c, queueSmallPicture, queueSmallPictureBroken)
