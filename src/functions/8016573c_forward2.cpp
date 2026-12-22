#include "ported.h"
#include "registry.h"

// 8016573c  u32 forward2(u32 a, u32 b, u32 c, u32 d)
//
// Calls the library function 801856dch with the arguments it was given and returns what that does, like forward1 (8016571ch) for another one.
//
// Side effects: what the library does.

using namespace game;

u32 game::forward2(u32 a, u32 b, u32 c, u32 d) { return call<u32>(0x801856dc, a, b, c, d); }

namespace {

// Drops the first one.
u32 forward2Broken(u32, u32 b, u32 c, u32 d) { return call<u32>(0x801856dc, 0, b, c, d); }

}  // namespace

PORT(0x8016573c, forward2, forward2Broken)
