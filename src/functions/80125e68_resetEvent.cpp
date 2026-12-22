#include "ported.h"
#include "registry.h"

// 80125e68  void resetEvent(Scene* scene)
//
// The scene with nothing going on, what startEvent (80125fach) and runPending (80126198h) start from: the halfwords at +26h and +28h and the word at +44h are -1, the words at +3ch and +40h are 0,
// and outside of it the slot of the event at 801af28ch is -1 and the halfword at 801af2a8h 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 slot>
void reset(u32 scene) {
    write<u16>(scene + 0x26, 0xffff);
    write<u16>(scene + 0x28, 0xffff);
    write<u16>(0x801af28c, slot);
    write<u32>(scene + 0x44, 0xffffffff);
    write<u32>(scene + 0x3c, 0);
    write<u32>(scene + 0x40, 0);
    write<u16>(0x801af2a8, 0);
}

}  // namespace

void game::resetEvent(u32 scene) { reset<-1>(scene); }

namespace {

// Takes slot 0 for none.
void resetEventBroken(u32 scene) { reset<0>(scene); }

}  // namespace

PORT(0x80125e68, resetEvent, resetEventBroken)
