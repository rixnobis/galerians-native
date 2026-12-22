#include "ported.h"
#include "registry.h"

// 80131998  void runOverlay()
//
// The task for the part of the game that comes from a file of its own, which is loaded behind the executable: the title and what can be chosen there, I think. Its address is in a table at 80191328h, 12 bytes for each such part (setMode, 80127dfch), and it takes no arguments.
// Fades to 255 at once (startFade, 8011cdach) and lets two frames pass. Starts the sound (startSound, 8012eba0h), closes the banks (closeBanks, 8012ed4ch), and has the rectangle at 8011a780h of video memory black (ClearImage, by way of a copy on the stack, and DrawSync).
// The first time, by the halfword at 80191f74h, which becomes 1, and unless the word at 80193e08h says otherwise, movie 0 is played (playMovie, 80133b8ch). Then a fade to 0, file 111 into slot 1 (loadSlot, 8011d0a8h), the same fade once more, 80184cf0h of the library, after which no task can be given anything to call, and the task 80184f4ch, which makes that work again, in any free slot. That
// one isn't given its arguments.
// From the file, 801f8228h is called first and then, every frame (nextFrame, 8018539ch), 801f83f8h with the scene at 801af308h until it returns -1, as a halfword.
// At the end setMode(1); the task from before is ended (80185334h, with the bit for its slot); dropFirstKind (8012f70ch) for the banks whose address is in the word at 801fd6ech, in the file; 80165364h, which is empty; and SsEnd and SsQuit, by where they are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 mode>
void run() {
    const Ref<u16> hasPlayed{0x80191f74};
    const Stack rectangle(32);
    for (u32 i = 0; i < 8; i++) write<u8>(rectangle.address() + i, read<u8>(0x8011a780 + i));
    startFade(255, 0, 1);
    library::nextFrame();
    library::nextFrame();
    startSound();
    closeBanks();
    library::clearImage(rectangle.address(), 0, 0, 0);
    library::drawSync(0);
    if (!hasPlayed) {
        if (!read<u32>(0x80193e08)) playMovie(0, 0);
        write<u16>(hasPlayed.address(), 1);
    }
    startFade(0, 0, 1);
    loadSlot(1, 111);
    startFade(0, 0, 1);
    library::forgetCalls();
    const s16 slot = library::startTask(0x80184f4c, 0, 0, 0);
    call(0x801f8228);
    s16 result;
    do {
        result = call<s32>(0x801f83f8, c_scene);
        library::nextFrame();
    } while (result != -1);
    setMode(mode);
    library::endTasks(1 << (slot & 31));
    dropFirstKind(read<u32>(0x801fd6ec));
    call(0x80168300);
    call(0x8016a990);
}

void runOverlay() { run<1>(); }

// Goes on with another part.
void runOverlayBroken() { run<2>(); }

}  // namespace

PORT(0x80131998, runOverlay, runOverlayBroken)
