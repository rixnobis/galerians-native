#include "ported.h"
#include "registry.h"

// 80121560  u32 twoWords(u32* out)
//
// Puts the word at 801adb64h to the address given and returns the one at 801adb60h.
//
// Side effects: that.
//
// No session has called it.

using namespace game;

namespace {

template <u32 second>
u32 two(Ptr<u32> out) {
    *out = read<u32>(second);
    return read<u32>(0x801adb60);
}

u32 twoWords(Ptr<u32> out) { return two<0x801adb64>(out); }

// The same one twice.
u32 twoWordsBroken(Ptr<u32> out) { return two<0x801adb60>(out); }

}  // namespace

PORT(0x80121560, twoWords, twoWordsBroken)
