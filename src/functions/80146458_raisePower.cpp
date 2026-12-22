#include "ported.h"
#include "registry.h"

// 80146458  void raisePower(Scene* scene, unused, s16 time)
//
// The player's power gets a level stronger, for a time: the time goes to the word at +688h of the scene, not under 0 and not over 200, and the level, the halfword at +68ch, goes up by one as long as it is under 3.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 highest>
void raise(u32 scene, s16 time) {
    const Ref<u16> level{scene + 0x68c};
    if (level < highest) write<u16>(level.address(), level + 1);
    write<s32>(scene + 0x688, time > 200 ? 200 : time < 0 ? 0 : time);
}

}  // namespace

void game::raisePower(u32 scene, u32, s16 time) { raise<3>(scene, time); }

namespace {

// Stops a level before.
void raisePowerBroken(u32 scene, u32, s16 time) { raise<2>(scene, time); }

}  // namespace

PORT(0x80146458, raisePower, raisePowerBroken)
