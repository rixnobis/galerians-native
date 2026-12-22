#include "effects.h"
#include "registry.h"

// 80149f5c  void shakeScreen()
//
// Has the whole picture sway in a circle, more and more, as long as the word at 80193254h isn't zero, which it sets to 1 itself. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h).
// It draws what is on the screen, the other frame buffer, over the one that is being drawn, half transparent, as four sprites of 160 wide with 16 bits a pixel: the left and the right half of the top 16 lines, and of the 224 below, which are in another page of texture for the first buffer. All of that is one chain on its own stack, once for each frame buffer, linked by hand:
// a packet that has the mask bit set from there on, 12 bytes at +118h, then the lower right part, 20 bytes at +0d8h with its SetDrawMode packet at +100h in front, the lower left at +98h and +0c0h, the upper right at +58h and +80h, the upper left at +18h and +40h, and one at +0 that ends the setting. The packets are 12 bytes for each buffer and the sprites 20.
// Each frame the way it is off goes up by one, until it is 97, and from then on down; below zero it is over. The angle goes on by 128 of 4096. All four are moved by the sine of it to the right and the cosine down, times that way, divided by 65536 and rounded toward zero, so by 6 at the most. The chain goes into entry 10 of the ordering table, by hand as well, its end first.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

struct Part {
    u32 at, mode;
    u16 x, y;
    u8 column;
};
// From the end of the chain to its start.
constexpr Part c_parts[] = {{0x18, 0x40, 0, 0, 0}, {0x58, 0x80, 160, 0, 32}, {0x98, 0xc0, 0, 16, 0}, {0xd8, 0x100, 160, 16, 32}};

u32 tag(u32 next, u32 length) { return (next & 0xffffff) | length << 24; }

template <s32 furthest>
void shake() {
    const Stack stack(376);
    const u32 chain = stack.address();
    const Ref<u32> isOn{0x80193254};
    write<u32>(isOn.address(), 1);
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u32 last = chain + buffer * 12, first = chain + 0x118 + buffer * 12;
        library::setMask(last, 0);
        u32 behind = last;
        for (const Part& part : c_parts) {
            const u32 sprite = chain + part.at + buffer * 20, mode = chain + part.mode + buffer * 12;
            // Where the other buffer has that part, in lines of video memory, and in which page.
            const s32 line = (buffer ? 0 : 240) + part.y;
            const u16 page = (line & 0x100) >> 4 | 0x100 | (part.x ? 2 : 0);
            write<u8>(sprite + 7, 102);
            write<u8>(sprite + 12, part.column);
            write<u8>(sprite + 13, line);
            write<u16>(sprite + 16, 160);
            write<u16>(sprite + 18, part.y ? 224 : 16);
            for (s32 k = 4; k < 7; k++) write<u8>(sprite + k, 128);
            library::setDrawMode(mode, 0, 0, page, 0);
            write<u32>(sprite, tag(behind, 4));
            write<u32>(mode, tag(sprite, 2));
            behind = mode;
        }
        library::setMask(first, 1);
        write<u32>(first, tag(behind, 2));
    }
    s32 way = 0, angle = 0;
    bool grows = true;
    while (isOn) {
        way += grows ? 1 : -1;
        if (way >= furthest) grows = false;
        if (way < 0) return;
        angle = (angle + 128) & 0xfff;
        const s32 buffer = frameBuffer();
        for (const Part& part : c_parts) {
            const u32 sprite = chain + part.at + buffer * 20;
            write<u16>(sprite + 8, library::rsin(angle) * way / 65536 + part.x);
            write<u16>(sprite + 10, library::rcos(angle) * way / 65536 + part.y);
        }
        const u32 entry = tableEntry(10), last = chain + buffer * 12;
        write<u32>(last, read<u32>(entry) | 0x2000000);
        write<u32>(entry, (chain + 0x118 + buffer * 12) & 0xffffff);
        library::nextCall();
    }
}

void shakeScreen() { shake<97>(); }

// Turns around earlier.
void shakeScreenBroken() { shake<60>(); }

}  // namespace

PORT(0x80149f5c, shakeScreen, shakeScreenBroken)
