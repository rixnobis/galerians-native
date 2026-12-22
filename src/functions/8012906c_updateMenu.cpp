#include "ported.h"
#include "registry.h"

// 8012906c  int updateMenu(Scene* scene)
//
// Opens the menus. The halfword at 80191340h counts the frames since one was asked for, 0 when none was, and the one at 80191342h says which: 0 for action 12, 1 for action 13.
//   Nothing asked for: looks whether the player asks now, with wantsAction12 (80128ea4h) and then wantsAction13 (80128f90h). If so it sets the two halfwords, the first to 1, sets bit 10 of the
//     scene's word at +0ae8h, calls setFlag17OnAll (80144084h) and dropShadeRequest.
//   Asked for: on the second frame it starts the task of the menu, 801354b4h or 8012af78h, in the first free slot and with the scene for its argument, and keeps the slot at
//     801afeaah. The counter goes up to 16 and stays there.
//   It is called off when the player has been hit, or is about to be (+176eh and +1770h), or the slot is negative, which startTask never returns: what closeMenu (801291dch) does, except
//     that the slot goes to -1 as well.
// Always returns 0.
// The task's second argument isn't given, so the task gets whatever was in $a3. It is a fourth argument here for that reason alone.
//
// 801239d0  void dropShadeRequest()
//
// Zeroes the halfword requestShade (801239f8h) sets, at 801adc88h.
//
// Side effects: those, and what the functions called do.

using namespace game;

void game::dropShadeRequest() { write<u16>(0x801adc88, 0); }

namespace {

// Sets it.
void dropShadeRequestBroken() { write<u16>(0x801adc88, 1); }

const Ptr<s16> c_frames{0x80191340}, c_which{0x80191342}, c_task{0x801afeaa};

template <s16 startsAt>
s32 update(Ptr<Scene> scene, u32 leftover) {
    const Actor player = *c_actors;
    if (*c_frames == 0) {
        s16 which;
        if (player.kind() == 0 && acceptsButton(scene, 12)) {
            which = 0;
        } else if (acceptsButton(scene, 13)) {
            which = 1;
        } else {
            return 0;
        }
        *c_which = which;
        *c_frames = 1;
        (*scene).flags() |= 0x400;
        setFlag17OnAll();
        dropShadeRequest();
        return 0;
    }
    bool goesOn = !player.wasHit() && !player.nextHit();
    if (goesOn && *c_frames == startsAt) {
        *c_task = library::startTask(*c_which ? 0x8012af78 : 0x801354b4, 0, scene.address(), leftover);
        goesOn = *c_task >= 0;
    }
    if (goesOn) {
        if (*c_frames < 16) *c_frames += 1;
        return 0;
    }
    (*scene).flags() &= ~0x400u;
    clearFlag17OnAll();
    requestShade();
    *c_frames = 0;
    *c_task = -1;
    return 0;
}

}  // namespace

s32 game::updateMenu(Ptr<Scene> scene, u32, u32, u32 leftover) { return update<2>(scene, leftover); }

namespace {

// Starts the task a frame early.
s32 updateMenuBroken(Ptr<Scene> scene, u32, u32, u32 leftover) { return update<1>(scene, leftover); }

}  // namespace

PORT(0x801239d0, dropShadeRequest, dropShadeRequestBroken)
PORT(0x8012906c, updateMenu, updateMenuBroken)
