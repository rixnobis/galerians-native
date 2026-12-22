#include "boot.h"
#include "registry.h"

// 80127e08  void mainTask()
//
// The first task, which mainLoop (8011c82ch) starts and which never ends. startSound (8012eba0h), closeBanks (8012ed4ch), setUpGame (80127c70h), the library's 80168300h and 8016a990h, and setMode (80127dfch) with 0.
// Then it runs the big parts of the game, one after the other. The mode, the signed halfword at 801afea0h, is the index in the table at 80191328h, 12 bytes for each, and the word at +8 is the function, which is started as a task and isn't given its arguments. The task's number goes to the word at 801afe0ch, its bit to 801afe10h, and the mode it was started for to the halfword at 801afe14h.
// Every frame sendLevels (80165860h) and playPattern (801659d8h), so what has the pad shake is done here, and then it waits for the next frame. When the mode is another one than that of the task, or the task is over, which its bit in the halfword at 801acb64h says, all other tasks are ended (80185334h with 0ffffh), and it goes on with the mode there is now.
//
// Side effects: those. It doesn't return.
//
// No session has called it.

using namespace game;

namespace {

template <u32 more>
void run() {
    startSound();
    closeBanks();
    setUpGame();
    call(0x80168300);
    call(0x8016a990);
    setMode(0);
    const Ref<s16> mode{0x801afea0}, started{0x801afe14};
    const Ref<u32> bit{0x801afe10};
    for (;;) {
        const s32 task = library::startTask(read<u32>(0x80191328 + (mode + more) * 12 + 8), 0, 0, 0);
        write<u32>(0x801afe0c, task);
        write<u32>(bit.address(), 1u << (task & 31));
        write<u16>(started.address(), mode);
        do {
            sendLevels();
            playPattern();
            library::nextFrame();
        } while (started == mode && read<s16>(0x801acb64) & bit);
        library::endTasks(0xffff);
    }
}

void mainTask() { run<0>(); }

// Starts another part.
void mainTaskBroken() { run<1>(); }

}  // namespace

PORT(0x80127e08, mainTask, mainTaskBroken)
