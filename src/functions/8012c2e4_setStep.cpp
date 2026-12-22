#include "ported.h"
#include "registry.h"

// 8012c2e4  void setStep(Player* player, int index)
//
// Puts a player (see loadStep, 8012c284h) on the step with that index: stores it and calls loadStep, unless it is there already. The
// comparison is between the signed halfword that is kept and the whole argument.
//
// Side effects: the index, and what loadStep changes. Returns nothing.

using namespace game;

namespace {

}  // namespace

void game::setStep(Ptr<Player> player, s32 index) {
    if ((*player).index() == index) return;
    (*player).index() = index;
    loadStep(player);
}

namespace {

// Loads the step again when it is the same one.
void setStepBroken(Ptr<Player> player, s32 index) {
    (*player).index() = index;
    loadStep(player);
}

}  // namespace

PORT(0x8012c2e4, setStep, setStepBroken)
