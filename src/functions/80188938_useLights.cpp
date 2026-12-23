#include "ported.h"
#include "registry.h"

// 80188938  void useLights(s32 on)
//
// Whether the three lights are used, the halfword at 801acaa8h. With 1 it becomes 1. With anything else switchLight (80188860h) switches all three off first, which does nothing when it is 0 already, and it becomes 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 lights>
void use(s32 on) {
    if (on != 1) {
        for (s32 i = 0; i < lights; i++) call(0x80188860, i, 0);
    }
    write<u16>(0x801acaa8, on == 1);
}

void useLights(s32 on) { use<3>(on); }

// Forgets the last one.
void useLightsBroken(s32 on) { use<2>(on); }

}  // namespace

PORT(0x80188938, useLights, useLightsBroken)
