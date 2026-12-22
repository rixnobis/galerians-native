#include "ported.h"
#include "registry.h"

// 8012e408  void setNumber(Actor* actor, s16 which, u16 value, s32 marks)
//
// Sets one of the four halfwords that resetNumbers (8012e3a8h) sets for an actor, of the eight bytes it has at 801b24f8h by its number, the halfword at +0. Bit 12 of the actor's flags is set when the last argument isn't zero, and cleared when it is. Nothing is checked.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 bit>
void set(u32 actor, s16 which, u16 value, s32 marks) {
    const u32 flags = read<u32>(actor + 0x1858);
    write<u32>(actor + 0x1858, marks ? flags | bit : flags & ~bit);
    write<u16>(0x801b24f8 + read<s16>(actor) * 8 + which * 2, value);
}

void setNumber(u32 actor, s16 which, u16 value, s32 marks) { set<0x1000>(actor, which, value, marks); }

// Another bit.
void setNumberBroken(u32 actor, s16 which, u16 value, s32 marks) { set<0x2000>(actor, which, value, marks); }

}  // namespace

PORT(0x8012e408, setNumber, setNumberBroken)
