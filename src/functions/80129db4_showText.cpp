#include "projector.h"
#include "registry.h"

// 80129db4  void showText(Scene* scene, const u32* number)
//
// The task that shows a text on the screen, a frame at a time (nextFrame, 8018539ch), until it is over. Bit 9 of the word at +0ae8h of the scene is set while it runs.
// The texts are where loadTexts (80129c28h) put them: the word at 80191448h is the address of a list that begins with 8441h, the number of texts, and the offset of each, from the address in the word at 8019144ch. If it doesn't begin with that, the text is the one whose address is in the word at 80191460h, and with too high a number the one in the word at 80191464h.
// What is laid out is the structure at 801afec0h (see wrapLine, 8012a18ch): the text's address goes to +8 and +0ch and its length to the halfword at +1eh. The items, at +28h, are given back if there were some, and there is new memory for 8 bytes for each character and 16 more. Then layOutText (8012a35ch), and the halfword at +18h becomes 1:
//   bit 1 clear   stepText (8012a028h) goes on with the text. When that is over, so is this
//   bit 1 set     something is waited for. With only bit 2 of the three behind it, for a button: action 14, in the halfword at 801ac8dch (isPressed, 80165cech), clears both.
//                 With only bit 4, for an answer: askYesNo (8012a804h) at (22, 164), and when that is negative, the answer, the halfword at +56h of its box at 801afef0h, goes to +1ah, bits 1 and 4 are cleared, and the player at +5ch of the box is given back (releaseBlock, 8012c260h).
//                 With anything else it goes on forever: bit 3, for a time, is something else's, I think
// Then the line the text is at, +2, moves to where it should be, +4, by 2 a frame, and drawText (8012a60ch).
// At the end +18h becomes zero, bit 2 of the word at +3ch of the scene, which says that there is a text, and bit 9 of the other are cleared, and the task ends.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 speed>
void show(Scene scene, Ptr<u32> number) {
    const Layout layout = c_layout;
    const Ref<u16> state{layout.base + 0x18};
    const Ref<s16> top{layout.base + 2}, target{layout.base + 4};
    const Ref<u32> items{layout.base + 0x28};
    const u32 box = 0x801afef0, list = read<u32>(0x80191448);
    scene.flags() |= 0x200u;
    u32 text;
    if (read<u16>(list) != 0x8441) {
        text = read<u32>(0x80191460);
    } else if (number[0] >= read<u16>(list + 2)) {
        text = read<u32>(0x80191464);
    } else {
        text = read<u32>(0x8019144c) + read<u32>(list + 4 + number[0] * 4);
    }
    write<u32>(layout.base + 8, text);
    write<u32>(layout.base + 12, text);
    const s16 length = library::lengthOf(text);
    write<u16>(layout.base + 0x1e, length);
    if (items) library::release(items);
    write<u32>(items.address(), library::allocate((length + 16) * 8));
    layOutText();
    write<u16>(state.address(), 1);
    while (true) {
        if (!(state & 2)) {
            if (!stepText(0, 0, 0, 0)) break;
        } else if ((state & 0x1c) == 4) {
            if (u16(isPressed(14, read<u16>(0x801ac8dc)))) write<u16>(state.address(), state & 0xfff9);
        } else if ((state & 0x1c) == 16) {
            if (askYesNo(box, 22, 164) < 0) {
                write<u16>(layout.base + 0x1a, read<u16>(box + 0x56));
                write<u16>(state.address(), state & 0xffed);
                releaseBlock(read<u32>(box + 0x5c), 0, 0, 0);
            }
        }
        if (top < target) {
            write<s16>(top.address(), s16(top + speed) > target ? s16(target) : s16(top + speed));
        } else if (top > target) {
            write<s16>(top.address(), s16(top - speed) < target ? s16(target) : s16(top - speed));
        }
        drawText();
        library::nextFrame();
    }
    write<u16>(state.address(), 0);
    write<u32>(scene.base + 0x3c, read<u32>(scene.base + 0x3c) & ~4u);
    scene.flags() &= ~0x200u;
}

void showText(Ptr<Scene> scene, Ptr<u32> number) { show<2>(*scene, number); }

// Moves a line at a time.
void showTextBroken(Ptr<Scene> scene, Ptr<u32> number) { show<1>(*scene, number); }

}  // namespace

PORT(0x80129db4, showText, showTextBroken)
