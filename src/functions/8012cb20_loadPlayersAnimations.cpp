#include "ported.h"
#include "registry.h"

// 8012cb20  s32 loadPlayersAnimations(void* to)
//
// Reads file 19 of the archive at 801acf60h to the address given (loadAnyhow, 8011c454h), and then writes that number into the first entry of the table claimEntry (8012ca08h) keeps, the halfword at 801bc7a0h. The first entry is the one actor 0 uses, so these should be the player's. Returns 0, the entry's index.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 number>
s32 load(u32 to) {
    loadAnyhow(0x801acf60, 19, to);
    write<u16>(0x801bc7a0, number);
    return 0;
}

}  // namespace

s32 game::loadPlayersAnimations(u32 to) { return load<19>(to); }

namespace {

// Writes down another one.
s32 loadPlayersAnimationsBroken(u32 to) { return load<18>(to); }

}  // namespace

PORT(0x8012cb20, loadPlayersAnimations, loadPlayersAnimationsBroken)
