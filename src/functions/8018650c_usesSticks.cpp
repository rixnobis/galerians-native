#include "ported.h"
#include "registry.h"

// 8018650c  u32 usesSticks(u8 port)
//
// What useSticks (801864b8h) has set of a pad, whose 64 bytes are at 801ac900h by its port, 0 or 1.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 bits>
u32 uses(u8 port) { return read<u8>(0x801ac900 + port * 64 + 59) & bits; }

u32 usesSticks(u8 port) { return uses<1>(port); }
u32 usesSticksBroken(u8 port) { return uses<3>(port); }

}  // namespace

PORT(0x8018650c, usesSticks, usesSticksBroken)
