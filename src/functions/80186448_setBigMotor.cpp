#include "ported.h"
#include "registry.h"

// 80186448  void setBigMotor(u8 port, u8 how)
//
// Sets the byte at the address in the word at +40 of a pad, 64 bytes each from 801ac900h on. That is what the second of its two motors is told.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <u32 size>
void setMotor(u8 port, u8 how) { write<u8>(read<u32>(0x801ac900 + port * size + 40), how); }

void setBigMotor(u8 port, u8 how) { setMotor<64>(port, how); }

// Not all of it.
void setBigMotorBroken(u8 port, u8 how) { setMotor<64>(port, how >> 1); }

}  // namespace

PORT(0x80186448, setBigMotor, setBigMotorBroken)
