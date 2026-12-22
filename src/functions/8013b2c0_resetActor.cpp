#include "ported.h"
#include "registry.h"

// 8013b2c0  void resetActor(Actor* actor)
//
// Sets an actor up from nothing: resetLights (80144174h) and clearHandlers (8013b584h), the latter for all four of them, and then most of what goes on with it to zero:
//   words       all from +17bch to +180ch: the place at +17c8h, the push at +17ech, the motion at +17f8h, and what is between them
//   the joint   three words at +9ch of parts 1 to 19, of which only 15 are parts (the rest is in what follows them)
//   halfwords   those in the list below
//   +74h        100, the only thing that isn't zero besides the four halfwords at +17b0h, the ranking of sortOthers (801435b0h), which become -1
//   +1858h      the flags: only bits 8, 9, 10, 12, 13 and 18 stay as they are, and bit 2 is set
// And two words outside, at 801c1760h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 kept>
void reset(u32 actor) {
    resetLights(actor);
    clearHandlers();
    for (u32 offset = 0x17bc; offset <= 0x180c; offset += 4) {
        write<u32>(actor + offset, 0);
    }
    for (s32 i = 1; i < 20; i++) {
        for (s32 k = 0; k < 3; k++) write<u32>(actor + i * 244 + 0x124 + k * 4, 0);
    }
    for (u32 offset : {108, 110, 112, 114, 118, 128, 130, 5018, 5024, 5034, 5980, 5982, 5984, 5986, 5992, 5994, 5996, 5998, 6000, 6004, 6006, 6008, 6016, 6018, 6028, 6072,
                       6160, 6164, 6166, 6168, 6182, 6184, 6188, 6190, 6228, 6236}) {
        write<u16>(actor + offset, 0);
    }
    write<u16>(actor + 116, 100);
    for (s32 i = 0; i < 4; i++) write<u16>(actor + 0x17b0 + i * 2, 0xffff);
    write<u32>(actor + 0x1858, (read<u32>(actor + 0x1858) & kept) | 4);
    write<u32>(0x801c1760, 0);
    write<u32>(0x801c1764, 0);
}

}  // namespace

void game::resetActor(u32 actor) { reset<0x43700>(actor); }

namespace {

// Clears bit 12 too.
void resetActorBroken(u32 actor) { reset<0x42700>(actor); }

}  // namespace

PORT(0x8013b2c0, resetActor, resetActorBroken)
