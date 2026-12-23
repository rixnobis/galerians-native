#include "ported.h"
#include "registry.h"

// 80190050  void modeWasRead(u8 how)
//
// What is called when CdlGetparam, 15, is through. With 5, an error, the same again. With 2, the word at 801acba4h has the mode the drive says it has. If there is no mode it should have, the word at 801acba8h being -1, or the two are the same, command 1, CdlNop, follows, with 801900f0h for what is called next, and otherwise 14, CdlSetmode, with that word and modeWasSet (8018ffe0h).
// With anything else nothing. How a command is sent is said there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// The next command, and what is called when it is done.
void send(u8 command, u32 parameter, u32 whenDone) {
    write<u32>(0x801acb34, whenDone);
    write<u32>(0x801acb2c, 0);
    write<u32>(0x801acb9c, command);
    call(0x80173328, command, parameter);
}

template <u8 next>
void go(u8 how) {
    if (how == 5) send(15, 0, 0x80190050);
    if (how != 2) return;
    const s32 wanted = read<s32>(0x801acba8);
    if (wanted == -1 || wanted == read<s32>(0x801acba4)) {
        send(next, 0, 0x801900f0);
    } else {
        send(14, 0x801acba8, 0x8018ffe0);
    }
}

void modeWasRead(u8 how) { go<1>(how); }
void modeWasReadBroken(u8 how) { go<2>(how); }

}  // namespace

PORT(0x80190050, modeWasRead, modeWasReadBroken)
