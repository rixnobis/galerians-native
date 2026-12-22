#include "ported.h"
#include "registry.h"

// 8012a294  void placeCharacter(int character)
//
// Adds a character to the text being laid out, in the structure at 801afec0h that wrapLine (8012a18ch) describes. The new item gets the character
// as its kind, the halfword at +16h of the structure, and the current x and y. Then x advances by the width of the character minus one. The widths
// are bytes at 80191364h, the first one being that of character 32; the index is not checked.
// When the halfword at +22h isn't zero, the new item becomes the place to break the line at, kept at +20h, and the halfword goes back to zero: whoever
// sets it means that a word starts here.
// Last it counts the item and calls wrapLine, so a character that ends past the line width takes its word to the next line right away.
//
// Side effects: the item, the structure, and what wrapLine changes. Returns nothing.

using namespace game;

namespace {

template <s32 overlap>
void place(s32 character) {
    const Layout layout = c_layout;
    const u16 index = layout.count();
    const Item item = layout.items()[index];
    item.kind() = character;
    item.other() = u16(layout.style());
    item.x() = u16(layout.x());
    item.y() = u16(layout.y());
    layout.x() += read<u8>(0x80191364 - ' ' + character) - overlap;
    if (layout.breakHere()) {
        layout.breakHere() = 0;
        layout.breakAt() = index;
    }
    layout.count() += 1;
    wrapLine();
}

}  // namespace

void game::placeCharacter(s32 character) { place<1>(character); }

namespace {

// Leaves the whole width.
void placeCharacterBroken(s32 character) { place<0>(character); }

}  // namespace

PORT(0x8012a294, placeCharacter, placeCharacterBroken)
