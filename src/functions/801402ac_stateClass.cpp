#include "ported.h"
#include "registry.h"

// 801402ac  int stateClass(const Actor* actor)
//
// Sorts the state of an actor, the halfword at +185ch, into four classes:
//   -1  14, 22, 23, 24, 45, 47, 49, 50, 51, 52, 53, 55
//    0  20, 21
//    2  2, 6, 7, 10, 39, 40, 42, 43, 54
//    1  everything else, including numbers there is no state for
// The caller in the hit code wants to know who can be hit, or how; which class is which is not settled by this function.
//
// Side effects: none.

using namespace game;

namespace {

s32 classify(u32 state) {
    switch (state) {
        case 14: case 22: case 23: case 24: case 45: case 47: case 49: case 50: case 51: case 52: case 53: case 55:
            return -1;
        case 20: case 21:
            return 0;
        case 2: case 6: case 7: case 10: case 39: case 40: case 42: case 43: case 54:
            return 2;
        default:
            return 1;
    }
}

}  // namespace

s32 game::stateClass(Ptr<Actor> actor) { return classify((*actor).state()); }

namespace {

// Has 41 along with 42.
s32 stateClassBroken(Ptr<Actor> actor) { return (*actor).state() == 41 ? 2 : classify((*actor).state()); }

}  // namespace

PORT(0x801402ac, stateClass, stateClassBroken)
