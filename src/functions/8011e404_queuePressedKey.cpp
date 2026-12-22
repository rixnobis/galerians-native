#include "keypad.h"
#include "registry.h"

// 8011e404  void queuePressedKey(s16 key)
//
// Draws the key that is pressed over the one of the background: a piece of the third picture, with palette 31168, as sprite 2, in entry 8 of the ordering table with the primitive for its page in front. For 99, the tall key, the piece starts at (0, 22) and goes where that one is, and for the others at 21 * (key modulo 10) in the first row, and
// goes where the cursor is, not where the key is. For 89, which is what deleting is, nothing is drawn.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 second>
void queue(s16 key) {
    if (key == 89) return;
    const Keypad keypad = c_keypad;
    if (key == 99) {
        setSprite(keypad.sprite(2), c_tallKey, 0, second, 31168);
    } else {
        setSprite(keypad.sprite(2), keyBox(keypad.column(), keypad.row()), key % 10 * 21, 0, 31168);
    }
    queueSprite(keypad.sprite(2), keypad.mode(2), keypad.picture(2)[0], 8);
}

}  // namespace

void game::queuePressedKey(s16 key) { queue<22>(key); }

namespace {

// One texel too high.
void queuePressedKeyBroken(s16 key) { queue<21>(key); }

}  // namespace

PORT(0x8011e404, queuePressedKey, queuePressedKeyBroken)
