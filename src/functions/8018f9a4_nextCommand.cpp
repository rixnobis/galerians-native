#include "drive.h"
#include "registry.h"

// 8018f9a4  void nextCommand()
//
// Goes on with the group of commands for the drive that is being done, whose address is in the word at 801acb88h (see drive.h). Its first word is how many it has, and the one at +4 which is next.
// If there is one, it is sent with CdControlF (80173328h), its first byte the command, and the address of its second word as the parameter, unless that word is 0. The words at 801acb34h, what is called when it is done, 801acb2ch and 801acb9ch become 8018feach, 0 and the command.
// If there is none, the function in the word at +12 is called with 0, if it isn't 0, and then the next group is begun. When the numbers at 801acb8ch and 801acb90h are the same there is none, and the word at 801acb94h becomes 0. Otherwise that becomes 1, the one at 801acb88h the address of the group with the first number, its word at +4 0, and the number one more, or 0 behind 15.
// If a mode is wanted, the word at 801acba8h not being -1, and the drive has another, by the one at 801acba4h, command 14 with that word is sent, with modeWasSet (8018ffe0h) for afterwards. Otherwise this function calls itself.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 groups>
void go() {
    const u32 group = read<u32>(0x801acb88);
    const s32 at = read<s32>(group + 4);
    if (at < read<s32>(group)) {
        const u32 command = group + 16 + at * 12;
        drive::send(read<u8>(command), read<u32>(command + 4) ? command + 4 : 0, 0x8018feac);
        return;
    }
    if (const u32 whenDone = read<u32>(group + 12)) call(whenDone, 0);
    drive::startNext<groups>();
}

void nextCommand() { go<16>(); }

// Uses only half of the groups.
void nextCommandBroken() { go<8>(); }

}  // namespace

PORT(0x8018f9a4, nextCommand, nextCommandBroken)
