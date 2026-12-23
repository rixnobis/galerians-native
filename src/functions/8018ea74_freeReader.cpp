#include "ported.h"
#include "registry.h"

// 8018ea74  s32 freeReader(s32* reader)
//
// Gives a reader (see findReader, 8018ece0h) back: its first word becomes -3, by 8018ed38h. Returns that.
//
// 8018ed38  s32 markFree(s32* reader)
//
// Does it.
//
// Side effects: that.

using namespace game;

namespace {

s32 markFree(Ptr<s32> reader) {
    reader[0] = -3;
    return -3;
}

s32 markFreeBroken(Ptr<s32> reader) {
    reader[0] = -2;
    return -2;
}

s32 freeReader(Ptr<s32> reader) { return markFree(reader); }
s32 freeReaderBroken(Ptr<s32> reader) { return markFreeBroken(reader); }

}  // namespace

PORT(0x8018ed38, markFree, markFreeBroken)
PORT(0x8018ea74, freeReader, freeReaderBroken)
