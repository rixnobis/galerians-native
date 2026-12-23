#include "ported.h"
#include "registry.h"

// 8018ffe0  void modeWasSet(u8 how)
//
// What is called when CdlSetmode, 14, is through, while the drive is made ready again. With 2, it went well, command 15, CdlGetparam, follows, without a parameter, with 80190050h for what is called next. With 5, an error, 14 again, with the parameter at 801acba8h and this function. With anything else nothing.
// A command is sent with CdControlF (80173328h), and its number and what is called then are in the words at 801acb9ch and 801acb34h; the word at 801acb2ch becomes 0.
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
    if (how == 2) send(next, 0, 0x80190050);
    if (how == 5) send(14, 0x801acba8, 0x8018ffe0);
}

void modeWasSet(u8 how) { go<15>(how); }
void modeWasSetBroken(u8 how) { go<16>(how); }

}  // namespace

PORT(0x8018ffe0, modeWasSet, modeWasSetBroken)
