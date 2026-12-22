#include "ported.h"
#include "registry.h"

// 8016571c  u32 forward1(u32 a, u32 b, u32 c, u32 d)
//
// Calls the library function 801855b4h with the arguments it was given and returns what that does. How many arguments there really are isn't visible here; four go along.
//
// Side effects: what the library does.

using namespace game;

u32 game::forward1(u32 a, u32 b, u32 c, u32 d) { return call<u32>(0x801855b4, a, b, c, d); }

namespace {

// Drops the first one.
u32 forward1Broken(u32, u32 b, u32 c, u32 d) { return call<u32>(0x801855b4, 0, b, c, d); }

}  // namespace

PORT(0x8016571c, forward1, forward1Broken)
