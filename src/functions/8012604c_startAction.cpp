#include "ported.h"
#include "registry.h"

// 8012604c  s32 startAction(Scene* scene, u32 which, u32 how, u32)
//
// Starts one of the things that can be done in a room, a record of 16 bytes in the list whose address is at +30h of the scene. The word at +0 of it is a function that is asked first, if there is one; when it says 0 nothing happens, and 0 is returned.
// Else, unless bit 13 of the high half of the third argument is set, all actors stop (setFlag17OnAll, 80144084h), bit 1 of the word at +3ch of the scene is set, and bit 10 of its flags, and bit 27 when that high half isn't 6. The function at +8 of the record starts as a task, in the last
// free slot, with the scene; the slot goes to the halfword at 801af28ch. When that word is -1 there is nothing to start, and -1 goes there. Returns 1.
// The function asked gets what is in the argument registers then: the scene, the place of the record in the list, in bytes, and the third argument as it came. The task gets the leftover $a3 as its second argument, either from the function asked or this one's own.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bit>
s32 start(Ptr<Scene> pointer, u32 which, u32 how, u32 leftover) {
    const Scene scene = *pointer;
    const u32 record = read<u32>(scene.base + 0x30) + which * 16;
    const u32 asked = read<u32>(record);
    if (asked) {
        if (!call<u32>(asked, pointer, which * 16, how, leftover)) return 0;
        leftover = leftoverA3();
    }
    const s32 kind = s32(how) >> 16;
    if (!(kind & bit)) setFlag17OnAll();
    scene.requests() |= 2;
    if (kind != 6) scene.flags() |= 0x8000000;
    scene.flags() |= 0x400;
    const u32 function = read<u32>(record + 8);
    write<u16>(0x801af28c, function == 0xffffffff ? -1 : library::startTask(function, -1, scene.base, leftover));
    return 1;
}

}  // namespace

s32 game::startAction(Ptr<Scene> scene, u32 which, u32 how, u32 leftover) { return start<0x2000>(scene, which, how, leftover); }

namespace {

s32 startActionBroken(Ptr<Scene> scene, u32 which, u32 how, u32 leftover) { return start<0x1000>(scene, which, how, leftover); }

}  // namespace

PORT(0x8012604c, startAction, startActionBroken)
