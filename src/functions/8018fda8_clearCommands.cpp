#include "ported.h"
#include "registry.h"

// 8018fda8  void clearCommands()
//
// Forgets all commands for the drive. The groups are at 801eb6e8h (see addCommand, 8018fb14h), and both the one being put together, in the word at 801acb84h, and the one being done, at 801acb88h, are the first one again, with nothing in it; their numbers in the words at 801acb8ch and 801acb90h are 0. The words at 801acb94h, 801acba4h, 801acb9ch and 801acb34h become 0 as well, and the one at 801acba8h -1.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 none>
void clear() {
    for (const u32 at : {0x801acb84, 0x801acb88}) write<u32>(at, 0x801eb6e8);
    for (const u32 at : {0x801acb8c, 0x801acb90, 0x801eb6e8, 0x801acb94, 0x801acba4, 0x801acb9c, 0x801acb34}) write<u32>(at, 0);
    write<s32>(0x801acba8, none);
}

void clearCommands() { clear<-1>(); }
void clearCommandsBroken() { clear<0>(); }

}  // namespace

PORT(0x8018fda8, clearCommands, clearCommandsBroken)
