#include "ported.h"
#include "registry.h"

// 8013177c  s16 playMenuSound2()
//
// Plays sound 2 of the first bank at the address in the word at 801bfbe0h, with playBank (8012fa98h), by any voice. It returns what that does.
//
// Side effects: that one's.

using namespace game;

namespace {

s16 playMenuSound2() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 2, -1); }

s16 playMenuSound2Broken() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 3, -1); }

}  // namespace

PORT(0x8013177c, playMenuSound2, playMenuSound2Broken)
