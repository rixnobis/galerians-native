#include "ported.h"
#include "registry.h"

// 80125e98  void setLimit(Scene* scene, u32 a, u32 b)
//
// Sets or drops something the scene has four words for, from 801af298h. The first and the last become 0 in any case. When a isn't zero, it goes to the third and b to the second, and bit 8 of the
// scene's word at +0ae8h is set. When it is zero, the third becomes -1, the second 0, and the bit is cleared, so -1 is for none.
// The name is a guess: a value that can be none, a second one, and two that start from zero.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 none>
void set(Ptr<Scene> scene, u32 a, u32 b) {
    const Ptr<u32> words{0x801af298};
    words[0] = 0;
    words[3] = 0;
    words[1] = a ? b : 0;
    words[2] = a ? a : none;
    if (a) {
        (*scene).flags() |= 0x100;
    } else {
        (*scene).flags() &= ~0x100u;
    }
}

}  // namespace

void game::setLimit(Ptr<Scene> scene, u32 a, u32 b) { set<0xffffffff>(scene, a, b); }

namespace {

// Uses 0 for none.
void setLimitBroken(Ptr<Scene> scene, u32 a, u32 b) { set<0>(scene, a, b); }

}  // namespace

PORT(0x80125e98, setLimit, setLimitBroken)
