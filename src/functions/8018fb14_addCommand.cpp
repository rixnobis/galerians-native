#include "ported.h"
#include "registry.h"

// 8018fb14  u32 addCommand(u32 command, const u32* parameter, u32 whenDone)
//
// Puts a command for the drive behind the others in the group that is being put together, whose address is in the word at 801acb84h. A group begins with the number of commands and has them from +16 on, 12 bytes each: the command, the word its parameter is in, or 0 without one, and the third argument. The parameter is read as a word although it can be a single byte. Returns 1.
// A group has room for eight, and this doesn't look.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 one>
u32 add(u32 command, Ptr<u32> parameter, u32 whenDone) {
    const Ptr<u32> group{read<u32>(0x801acb84)};
    const Ptr<u32> last = group + 4 + group[0] * 3;
    last[1] = parameter ? u32(parameter[0]) : 0;
    last[2] = whenDone;
    last[0] = command;
    group[0] += one;
    return 1;
}

u32 addCommand(u32 command, Ptr<u32> parameter, u32 whenDone) { return add<1>(command, parameter, whenDone); }
u32 addCommandBroken(u32 command, Ptr<u32> parameter, u32 whenDone) { return add<2>(command, parameter, whenDone); }

}  // namespace

PORT(0x8018fb14, addCommand, addCommandBroken)
