#include "ported.h"
#include "registry.h"

// 80186468  u32 isSmallMotorOn(u8 port)
//
// Bit 0 of the byte for the small motor of a pad, whose 64 bytes are at 801ac900h by its port: its address is at +36.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 bits>
u32 smallMotor(u8 port) { return read<u8>(read<u32>(0x801ac900 + port * 64 + 36)) & bits; }

u32 isSmallMotorOn(u8 port) { return smallMotor<1>(port); }
u32 isSmallMotorOnBroken(u8 port) { return smallMotor<3>(port); }

}  // namespace

PORT(0x80186468, isSmallMotorOn, isSmallMotorOnBroken)
