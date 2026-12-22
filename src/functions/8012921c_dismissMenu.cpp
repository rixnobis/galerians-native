#include "ported.h"
#include "registry.h"

// 8012921c  void dismissMenu(Scene* scene, unused, unused, u32 leftover)
//
// What happens when a menu is left. Sets the halfword at 801afeaah to -1, calls closeMenu (801291dch) unless the halfword at 801afea8h is 1, and zeroes the one at 80191340h.
// Then, by the signed halfword at 801c1498h: when it is negative, bit 10 of the scene's word at +0ae8h is cleared and requestShade called. Otherwise something was chosen that has to go on in the room, and
// if isAllowed (80126200h) says so, startEvent (80125fach) starts the function 801292c0h, freezing the actors, and bit 27 of the scene's word, which that sets, is cleared again.
// startEvent's fourth argument is what $a3 had.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool keepsBit>
void dismiss(Ptr<Scene> pointer, u32 leftover) {
    const Scene scene = *pointer;
    write<u16>(0x801afeaa, 0xffff);
    if (read<s16>(0x801afea8) != 1) closeMenu(pointer);
    const s16 chosen = read<s16>(0x801c1498);
    write<u16>(0x80191340, 0);
    if (chosen < 0) {
        scene.flags() &= ~0x400u;
        requestShade();
        return;
    }
    if (!isAllowed(pointer)) return;
    startEvent(pointer, 0x801292c0, 1, leftover);
    if (!keepsBit) scene.flags() &= ~0x08000000u;
}

}  // namespace

void game::dismissMenu(Ptr<Scene> scene, u32, u32, u32 leftover) { dismiss<false>(scene, leftover); }

namespace {

// Leaves the bit startEvent set.
void dismissMenuBroken(Ptr<Scene> scene, u32, u32, u32 leftover) { dismiss<true>(scene, leftover); }

}  // namespace

PORT(0x8012921c, dismissMenu, dismissMenuBroken)
