#include "effects.h"
#include "registry.h"

// 80149b5c  void blurScreen(s32 frames)
//
// Has each picture mixed with the one before it, for so many frames, so that what moves leaves a trail. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h). Sets the word at 80193254h to 1, the one shakeScreen (80149f5ch) goes on by, and doesn't look at it.
// For each frame buffer there is a list of packets on its own stack, which is ready before the first frame: SetDrawStp with 1, four textured rectangles that blend, all with (128, 128, 128) and 160 wide, each after a SetDrawMode for its page of texture, and SetDrawStp with 0. The texture is the other frame buffer, in 15 bits:
//   at (0, 0) and (160, 0)     16 high, from the line where the other buffer begins, 240 or 0
//   at (0, 16) and (160, 16)   224 high, from 16 lines further down
// with the texels from 0 on in page 0 and from 32 on in page 2, 64 to a page. That the upper part is by itself is because a page ends at 256.
// They are linked by hand, from the last to the first in the order given here, which is the one they are drawn in backwards: SetDrawStp with 1, the rectangle at (160, 16) with its mode in front of it, then (0, 16), (160, 0) and (0, 0).
// Each frame the list goes into entry 10 of the ordering table. The link of its last packet is made with an or, so what is in that entry must have nothing in its upper byte.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 wide>
void blur(s32 frames) {
    write<u32>(0x80193254, 1);
    const Stack stack(368);
    const u32 packets = stack.address(), last = packets + 280;
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const s32 other = buffer ^ 1;
        u32 before = packets + buffer * 12;
        const auto after = [&](u32 packet, u32 words) {
            write<u32>(packet, (before & 0xffffff) | words << 24);
            before = packet;
        };
        library::setMask(before, 0);
        for (s32 i = 0; i < 4; i++) {
            const u32 sprite = packets + 24 + i * 64 + buffer * 20, mode = packets + 64 + i * 64 + buffer * 12;
            const bool right = i & 1, lower = i & 2;
            // The line of video memory the page is for.
            const s32 line = lower ? other * 256 : other * 240;
            write<u8>(sprite + 7, 102);
            write<u16>(sprite + 8, right ? 160 : 0);
            write<u16>(sprite + 10, lower ? 16 : 0);
            write<u8>(sprite + 12, right ? 32 : 0);
            write<u8>(sprite + 13, lower ? buffer * 16 : other * 240);
            write<u16>(sprite + 16, wide);
            write<u16>(sprite + 18, lower ? 224 : 16);
            for (s32 k = 4; k < 7; k++) write<u8>(sprite + k, 128);
            library::setDrawMode(mode, 0, 0, 0x100 | (right ? 2 : 0) | (line & 0x100) >> 4 | (line & 0x200) << 2, 0);
            after(sprite, 4);
            after(mode, 2);
        }
        library::setMask(last + buffer * 12, 1);
        after(last + buffer * 12, 2);
    }
    for (; frames > 0; frames--) {
        const u32 entry = tableEntry(10);
        write<u32>(packets + frameBuffer() * 12, read<u32>(entry) | 2 << 24);
        write<u32>(entry, (last + frameBuffer() * 12) & 0xffffff);
        library::nextCall();
    }
}

void blurScreen(s32 frames) { blur<160>(frames); }

// Leaves out a column.
void blurScreenBroken(s32 frames) { blur<159>(frames); }

}  // namespace

PORT(0x80149b5c, blurScreen, blurScreenBroken)
