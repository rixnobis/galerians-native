#include "ported.h"
#include "registry.h"

// 80125eec  void startPrepared(Scene* scene, u32, u32, u32)
//
// Starts what was prepared at 801af298h, a record like those of startAction (8012604ch): if its first word isn't zero, that function is asked, and says no with 0. Else all actors stop (setFlag17OnAll, 80144084h), bit 1 of the word at +3ch of the scene is set, and bits 10 and 27 of its flags. When
// the word at +8 isn't -1, the halfword at +26h of the scene becomes 99 and that function starts as a task, in the first free slot, with the scene; the slot, or else the -1, goes to the halfword at 801af28ch. Then runPending (80126198h).
// Either way bit 8 of the flags is cleared at the end.
// The other three arguments are what is left in those registers: the function asked gets them, and the last one is the task's second argument, unless there was one to ask, which leaves its own there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 mark>
void start(Ptr<Scene> pointer, u32 a1, u32 a2, u32 leftover) {
    const Scene scene = *pointer;
    const Ptr<u32> record{0x801af298};
    const u32 asked = record[0];
    bool goes = true;
    if (asked) {
        goes = call<u32>(asked, pointer, a1, a2, leftover);
        leftover = leftoverA3();
    }
    if (goes) {
        setFlag17OnAll();
        scene.requests() |= 2;
        scene.flags() |= 0x8000400;
        s32 slot = -1;
        if (record[2] != 0xffffffff) {
            write<u16>(scene.base + 0x26, mark);
            slot = library::startTask(record[2], 0, scene.base, leftover);
        }
        write<u16>(0x801af28c, slot);
        runPending(pointer);
    }
    scene.flags() &= ~0x100u;
}

}  // namespace

void game::startPrepared(Ptr<Scene> scene, u32 a1, u32 a2, u32 leftover) { start<99>(scene, a1, a2, leftover); }

namespace {

void startPreparedBroken(Ptr<Scene> scene, u32 a1, u32 a2, u32 leftover) { start<98>(scene, a1, a2, leftover); }

}  // namespace

PORT(0x80125eec, startPrepared, startPreparedBroken)
