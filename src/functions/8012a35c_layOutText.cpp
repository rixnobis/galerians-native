#include "ported.h"
#include "registry.h"

// 8012a35c  void layOutText()
//
// Turns a text for the screen into items, in the structure at 801afec0h that wrapLine (8012a18ch) describes. The address of the text is at +0ch and stays at its end. First the structure is set up: 8 at +0, 207 at +2 and +4, a line width of 304, and x, y, the number of items, the style and both about
// breaking the line zero.
// A character becomes an item by placeCharacter (8012a294h), except for a space or a tab, which only moves x on by 8 and says that a word starts after it, and for "$", which goes with the letter behind it, small or capital:
//   R  a new line: an item of kind 1, x to 0, y down 15, and the next item is where to break
//   L  a new page: the same with kind 2 and y to 0
//   W  an item of kind 3
//   Y  one of kind 5
//   P  one of kind 4, whose halfword at +2 is the number in the brackets behind it (takeBrackets, 80129d00h, and number, 80129d94h)
//   C  no item; the number in the brackets becomes the style
//   $  a "$" as a character
// Behind any other character a "$" is left out, and that character is taken for itself. The kinds 1 to 5 leave the rest of their items as it was.
// At the end of the text there is an item of kind 0, but the number of items goes back to zero, and so does the halfword at +24h.
// The two functions for the brackets get the address of 32 bytes on the stack.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 lineHeight>
void layOut() {
    const Layout layout = c_layout;
    const Ref<u32> text(layout.base + 0x0c);
    const auto skip = [&](u32 count) { write<u32>(layout.base + 0x0c, text + count); };
    const Ptr<Item> items = layout.items();
    layout.count() = 0;
    layout.style() = 0;
    layout.x() = 0;
    layout.y() = 0;
    layout.left() = 8;
    layout.top() = 207;
    write<u16>(layout.base + 4, 207);
    layout.width() = 304;
    layout.breakAt() = 0;
    layout.breakHere() = 0;

    const auto add = [&](u16 kind) {
        const u16 index = layout.count();
        items[index].kind() = kind;
        layout.count() = index + 1;
        return index;
    };
    const auto numberBehind = [&] {
        const Stack stack(32);
        skip(1);
        write<u32>(layout.base + 0x0c, takeBrackets(text, stack.address()));
        return number(stack.address());
    };
    while (u8 character = read<u8>(text)) {
        if (character == '$') {
            skip(1);
            character = read<u8>(text);
            switch (character) {
                case 'R':
                case 'r':
                    add(1);
                    layout.x() = 0;
                    layout.breakHere() = 0;
                    layout.y() += lineHeight;
                    layout.breakAt() = layout.count();
                    skip(1);
                    break;
                case 'L':
                case 'l':
                    add(2);
                    layout.x() = 0;
                    layout.y() = 0;
                    layout.breakHere() = 0;
                    layout.breakAt() = layout.count();
                    skip(1);
                    break;
                case 'W':
                case 'w':
                    add(3);
                    skip(1);
                    break;
                case 'Y':
                case 'y':
                    add(5);
                    skip(1);
                    break;
                case 'P':
                case 'p': {
                    const u16 index = layout.count();
                    items[index].kind() = 4;
                    items[index].other() = numberBehind();
                    layout.count() = index + 1;
                    break;
                }
                case 'C':
                case 'c':
                    layout.style() = numberBehind();
                    break;
                case '$':
                    placeCharacter(character);
                    skip(1);
                    break;
            }
        } else if (character == ' ' || character == 9) {
            layout.breakHere() = 1;
            layout.x() += 8;
            skip(1);
        } else {
            placeCharacter(character);
            skip(1);
        }
    }
    items[layout.count()].kind() = 0;
    layout.start() = 0;
    layout.count() = 0;
}

}  // namespace

void game::layOutText() { layOut<15>(); }

namespace {

// Has the lines closer together.
void layOutTextBroken() { layOut<14>(); }

}  // namespace

PORT(0x8012a35c, layOutText, layOutTextBroken)
