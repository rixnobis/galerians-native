#include "ported.h"
#include "registry.h"

// 80186490  u32 speedOfBigMotor(u8 port)
//
// The byte for the big motor of a pad, whose 64 bytes are at 801ac900h by its port: its address is at +40.
//
// Side effects: none.

using namespace game;

namespace {

template <u32 field>
u32 motor(u8 port) { return read<u8>(read<u32>(0x801ac900 + port * 64 + field)); }

u32 speedOfBigMotor(u8 port) { return motor<40>(port); }

// The other one.
u32 speedOfBigMotorBroken(u8 port) { return motor<36>(port); }

}  // namespace

PORT(0x80186490, speedOfBigMotor, speedOfBigMotorBroken)
