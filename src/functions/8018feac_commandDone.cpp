#include "drive.h"
#include "registry.h"

// 8018feac  void commandDone(u8 how, u32 answer)
//
// What is called when a command of a group (see drive.h) is through. With 2, it went well, the function in the third word of the command is called with the address of the answer, if it isn't 0, the word at +4 of the group goes on by one, and nextCommand (8018f9a4h) follows.
// With 5, an error, the word at +8, how often that may happen, is one less, if it is above 0. If it isn't 0 then, command 1, CdlNop, is sent, with 8018ffa8h for afterwards, which tries it again. Otherwise the function in the word at +12 is called with 1, if it isn't 0, and all commands are forgotten (clearCommands, 8018fda8h). With anything else nothing.
// The address of the group is in the word at 801acb88h, and read again after the calls.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 least>
void done(u8 how, u32 answer) {
    const Ref<u32> group(0x801acb88);
    if (how == 2) {
        const u32 whenDone = read<u32>(group + 16 + read<u32>(group + 4) * 12 + 8);
        if (whenDone) call(whenDone, answer);
        Ref<u32>(group + 4) += 1;
        call(0x8018f9a4);
    } else if (how == 5) {
        Ref<s32> tries(group + 8);
        if (tries > 0) tries -= 1;
        if (tries != 0 && tries != least) {
            drive::send(1, 0, 0x8018ffa8);
            return;
        }
        const u32 whenDone = read<u32>(group + 12);
        if (whenDone) call(whenDone, 1);
        call(0x8018fda8);
    }
}

void commandDone(u8 how, u32 answer) { done<0>(how, answer); }

// Gives up one try too early.
void commandDoneBroken(u8 how, u32 answer) { done<1>(how, answer); }

}  // namespace

PORT(0x8018feac, commandDone, commandDoneBroken)
