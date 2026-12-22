#include "ported.h"
#include "registry.h"

// 801401d0  void loadAllAnimations(...)
//
// Loads the animations of the player and of the four actors, each file to the address in the word at 80191318h and from there with addBlock (8012ccach) into the memory for them: loadPlayersAnimations (8012cb20h) with 68 records, and for each actor whose kind isn't -1, the player among them, loadActorsAnimations (8012cb58h) with 33, by the number they return.
// The first addBlock gets for its owner what is in $s0, which this function never sets: a mistake, but one it doesn't matter for, since that is only used for an index of 5 or more and here it is 0. The port hands on the caller's.
//
// Side effects: those of the three. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 count>
void load() {
    const Ref<u32> file{0x80191318};
    const u32 owner = leftoverS0();
    const s16 index = loadPlayersAnimations(file);
    addBlock(owner, file, index, count);
    for (u32 i = 0; i < 4; i++) {
        const u32 actor = c_actors.address() + i * 6336;
        if (read<s16>(actor + 4) == -1) continue;
        const s16 own = loadActorsAnimations(actor, file);
        addBlock(actor, file, own, 33);
    }
}

void loadAllAnimations() { load<68>(); }

// Leaves out the player's last one.
void loadAllAnimationsBroken() { load<67>(); }

}  // namespace

PORT(0x801401d0, loadAllAnimations, loadAllAnimationsBroken)
