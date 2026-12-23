#include "ported.h"
#include "registry.h"

// 8018fb78  void takeAnswer()
//
// Looks whether the drive has answered the command that was sent, whose number is in the word at 801acb9ch, and has what comes next done. With 0 there none was. CdReady(1) (80173184h) says what came and writes the answer; with 0 nothing came. CdLastCom (80173060h) is what the answer is for, and goes to the word at 801acba0h.
// If that isn't 16 or 17, which say where the drive is, the first byte of the answer is its status and goes to the word at 801acb98h. If it is 15, CdlGetparam, and 2 came, that it is done, the second byte, the mode, goes to the one at 801acba4h.
// When 5 came, an error, and bit 4 of the status in the word at 801acb98h is set, the lid is open: all commands are forgotten (clearCommands, 8018fda8h), and the function at +12 of the group that was being done, whose address was in the word at 801acb88h before that, is called with 2, unless it is 0.
// Otherwise, if the answer is for the command that was sent, the word at 801acb9ch becomes 0 and the function in the one at 801acb34h is called with what came, as a byte, and the address of the answer.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 lid>
void take() {
    Ref<u32> sent(0x801acb9c), answered(0x801acba0), status(0x801acb98);
    if (!sent) return;
    const Stack answer(8);
    const u32 came = call<u32>(0x80173184, 1, answer.address());
    if (!came) return;
    const u32 command = call<u32>(0x80173060);
    answered = command;
    if (command != 16 && command != 17) status = read<u8>(answer.address());
    if (command == 15 && came == 2) write<u32>(0x801acba4, read<u8>(answer.address() + 1));
    if (came == 5 && status & lid) {
        const u32 whenDone = read<u32>(read<u32>(0x801acb88) + 12);
        call(0x8018fda8);
        if (whenDone) call(whenDone, 2);
        return;
    }
    if (answered != sent) return;
    const u32 next = read<u32>(0x801acb34);
    sent = 0;
    call(next, u8(came), answer.address());
}

void takeAnswer() { take<0x10>(); }

// Looks at whether the motor is on.
void takeAnswerBroken() { take<0x02>(); }

}  // namespace

PORT(0x8018fb78, takeAnswer, takeAnswerBroken)
