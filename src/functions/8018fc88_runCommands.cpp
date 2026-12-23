#include "drive.h"
#include "registry.h"

// 8018fc88  void runCommands(u32 whenDone, s32 tries)
//
// Closes the group of commands for the drive that is being put together, whose address is in the word at 801acb84h (see drive.h): the word at +12 becomes the first argument, what is called when all are done, and the one at +8 the second, how often a command may fail. The number at 801acb90h goes on by one, or to 0 behind 15, the one with that number is put together from now on, and has 0 commands.
// If none is being done, the word at 801acb94h being 0, the next one is begun, as in nextCommand (8018f9a4h), which is called for its first command.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 groups>
void close(u32 whenDone, s32 tries) {
    const u32 group = read<u32>(0x801acb84);
    write<s32>(group + 8, tries);
    write<u32>(group + 12, whenDone);
    const s32 next = (read<s32>(0x801acb90) + 1) % groups;
    write<s32>(0x801acb90, next);
    write<u32>(0x801acb84, drive::c_groups + next * 112);
    write<u32>(drive::c_groups + next * 112, 0);
    if (!read<u32>(0x801acb94)) drive::startNext<16>();
}

void runCommands(u32 whenDone, s32 tries) { close<16>(whenDone, tries); }
void runCommandsBroken(u32 whenDone, s32 tries) { close<15>(whenDone, tries); }

}  // namespace

PORT(0x8018fc88, runCommands, runCommandsBroken)
