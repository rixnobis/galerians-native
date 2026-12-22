#include "boot.h"
#include "registry.h"

// 8011c82c  void mainLoop()
//
// What the program does once it runs. It gets ready the streams (prepareStreams, 80165488h), the library for the screen (its 80187df4h and 801882a8h), a frame in black (startFrame, 8011c73ch), what a fade is drawn with (prepareFade, 8011c4b8h) and the slots of loadSlot (forgetSlots, 8011cfd0h). 8011c5ach, here with it, zeroes the three halfwords from 80190df8h on. The word at 801ace2ch, the colour of the background, is 0, and there is no fade (resetFade, 8011c7d4h).
// Then 80127e08h becomes the first task (the library's 80185090h), and all tasks run once (801850c4h). From then on, every frame, until the word at 80190e04h isn't zero:
//   the time played (tickPlayTime, 80127060h), and startFrame with the colour of the background
//   a step of the fade: the halfword at 801acc42h is how bright it is, and the one at 801acc40h how bright it is to be. When it has to go up fadeUp (8011cb64h) says what it is now, and when it has to go down fadeDown (8011cc88h), both with nothing but zeroes
//   unless it is 255 or more and is to stay so, the quadrilateral of this frame is drawn over the screen, all of its corners in 255 less that, and its drawing mode before it: both go into the entry the halfword at 80190e02h says
//   all tasks run once. The halfword at 80190e00h is 0, the text of the queue is drawn (flushQueue, 8012e584h), and the frame is shown (showFrame, 8011c648h)
// At the end the library's 80168300h and 8016a990h, and ResetGraph(3).
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 full>
void loop() {
    prepareStreams();
    call(0x80187df4);
    call(0x801882a8);
    startFrame(0);
    prepareFade();
    forgetSlots();
    for (u32 i = 0; i < 3; i++) write<u16>(0x80190df8 + i * 2, 0);
    write<u32>(0x801ace2c, 0);
    resetFade();
    call(0x80185090, 0x80127e08u);
    call(0x801850c4);
    while (!read<u32>(0x80190e04)) {
        tickPlayTime();
        startFrame(read<u32>(0x801ace2c));
        const Ref<s16> target{0x801acc40}, bright{0x801acc42};
        const s16 from = bright, to = target;
        if (from != to) write<u16>(bright.address(), from < to ? fadeUp(0, 0, 0) : fadeDown(0, 0, 0));
        if (from != to || from < full) {
            const u8 dark = 255 - bright;
            for (u32 i = 4; i < 36; i += 8) {
                for (u32 k = 0; k < 3; k++) write<u8>(0x801acbd0 + frameBuffer() * 36 + i + k, dark);
            }
            library::addPrim(tableEntry(read<s16>(0x80190e02)), 0x801acbd0 + frameBuffer() * 36);
            library::addPrim(tableEntry(read<s16>(0x80190e02)), 0x801acc20 + frameBuffer() * 12);
        }
        call(0x801850c4);
        write<u16>(0x80190e00, 0);
        flushQueue();
        showFrame();
    }
    call(0x80168300);
    call(0x8016a990);
    call(0x801789a0, 3);
}

void mainLoop() { loop<255>(); }

// Draws it when nothing is dark, too.
void mainLoopBroken() { loop<256>(); }

}  // namespace

PORT(0x8011c82c, mainLoop, mainLoopBroken)
