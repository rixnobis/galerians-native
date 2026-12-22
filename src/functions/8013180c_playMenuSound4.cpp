#include "ported.h"
#include "registry.h"

// 8013180c  s16 playMenuSound4()
//
// Plays sound 4 of the first bank at the address in the word at 801bfbe0h, with playBank (8012fa98h), by any voice. It returns what that does.
//
// Side effects: that one's.

using namespace game;

namespace {

s16 playMenuSound4() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 4, -1); }

s16 playMenuSound4Broken() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 5, -1); }

}  // namespace

PORT(0x8013180c, playMenuSound4, playMenuSound4Broken)
