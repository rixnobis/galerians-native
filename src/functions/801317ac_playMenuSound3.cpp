#include "ported.h"
#include "registry.h"

// 801317ac  s16 playMenuSound3()
//
// Plays sound 3 of the first bank at the address in the word at 801bfbe0h, with playBank (8012fa98h), by any voice. It returns what that does.
//
// Side effects: that one's.

using namespace game;

namespace {

s16 playMenuSound3() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 3, -1); }

s16 playMenuSound3Broken() { return playBank(Ptr<Bank>(read<u32>(0x801bfbe0)), 0, 4, -1); }

}  // namespace

PORT(0x801317ac, playMenuSound3, playMenuSound3Broken)
