#include "ported.h"
#include "registry.h"

// 80125fac  void startEvent(Scene* scene, u32 function, s16 freezes)
//
// Starts something that goes on in the room by itself, the opposite of endEvent (80126134h): a task with that function, in the last free slot and with the scene for its argument. The slot
// goes to the halfword at 801af28ch.
// Before that it sets bit 1 of the word at +3ch of the scene and bit 27 of the one at +0ae8h, and the halfwords at +26h and +28h to 99 and -1. When freezes is 1, and only then, it
// also calls setFlag17OnAll (80144084h) and sets bit 10 of the word at +0ae8h.
// The task's second argument isn't given; as in updateMenu (8012906ch) it is whatever $a3 had, and is a fourth argument here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 slot>
void start(Ptr<Scene> scene, u32 function, s16 freezes, u32 leftover) {
    if (freezes == 1) {
        setFlag17OnAll();
        (*scene).flags() |= 0x400;
    }
    write<u16>(scene.address() + 0x26, 99);
    write<u16>(scene.address() + 0x28, 0xffff);
    (*scene).requests() |= 2;
    (*scene).flags() |= 0x08000000;
    write<u16>(0x801af28c, library::startTask(function, slot, scene.address(), leftover));
}

}  // namespace

void game::startEvent(Ptr<Scene> scene, u32 function, s16 freezes, u32 leftover) { start<-1>(scene, function, freezes, leftover); }

namespace {

// Takes the first free slot.
void startEventBroken(Ptr<Scene> scene, u32 function, s16 freezes, u32 leftover) { start<0>(scene, function, freezes, leftover); }

}  // namespace

PORT(0x80125fac, startEvent, startEventBroken)
