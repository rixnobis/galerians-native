#include "ported.h"
#include "registry.h"

// 801317dc  s16 playMenuSound1()
//
// Plays sound 1 of the first bank at the address in the word at 801bfbe0h, with playBank (8012fa98h), by any voice, as playMenuSound4 (8013180ch) and its like. It returns what that does.
//
// Side effects: that one's.
//
// No session has called it.

using namespace game;

namespace {

s16 playMenuSound1() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 1, -1); }
s16 playMenuSound1Broken() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 0, -1); }

}  // namespace

PORT(0x801317dc, playMenuSound1, playMenuSound1Broken)
