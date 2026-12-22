#include "ported.h"
#include "registry.h"

// 80121580  int isBlocked(const int* x, const int* y)
//
// Returns 1 when the point is where one of the collision shapes of the room does not want it, by touchesShape (80121344h), and 0 otherwise. The
// number of shapes is the word at 801adb64h and their address the one at 801adb60h.
// The original asks the same question over all of the shapes as many times as there are shapes. Nothing changes from one time to the next, so the port
// asks once.
//
// Side effects: none.

using namespace game;

s32 game::blocked(s32 x, s32 y) { return touchesShape(x, y, read<s32>(0x801adb64), Ptr<Shape>(read<u32>(0x801adb60))); }

namespace {

s32 isBlocked(Ptr<s32> x, Ptr<s32> y) { return blocked(*x, *y); }

// Forgets the last shape.
s32 isBlockedBroken(Ptr<s32> x, Ptr<s32> y) {
    return touchesShape(*x, *y, read<s32>(0x801adb64) - 1, Ptr<Shape>(read<u32>(0x801adb60)));
}

}  // namespace

PORT(0x80121580, isBlocked, isBlockedBroken)
