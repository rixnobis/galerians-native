#include "ported.h"
#include "registry.h"

// 801380e4  void raiseValue(Scene* scene, s16 isSlow)
//
// What a drug does, which useChosenDrug (801292c0h) starts: a value goes to where it should be, a step each frame. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h). The drug is the halfword at 801c149ah, read once.
//   0, 1, 2   the words at +670h, +674h and +678h of the scene go up to 200
//   3         the player's health, the halfword at +1824h, goes up to 200, by a 20th of what is missing, and then the halfword at +66ah of the scene is 200 as well
//   4         the halfword at +664h of the scene goes down to 0, and then setHint (8014949ch) with zeros; the halfword at 801af970h and the player's at +182ch and +182eh become zero
//   5         it goes up to 100, by a 15th of what is missing, and then setHint with 100 and 0. The value itself is left short of it
//   6         raisePower (80146458h) with 200, and that is all
//   others    nothing
// The step is what is missing at the beginning divided by 45, or by 1 when it isn't slow, but at least 1. For the first four it is over when the value less the step is 200 or more, so the value goes past 200 by up to a step and is put back; for 4 and 5 it is over when no more than a step is missing.
// It ends after a frame as well when the room is left, by bit 2 of the word at +0ae8h of the scene.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 frames>
void raiseIt(u32 scene, s16 isSlow) {
    const s32 parts = isSlow ? frames : 1;
    const s16 drug = read<s16>(0x801c149a);
    const u32 player = c_actors.address();
    const Ref<u16> level{scene + 0x664};
    const Ref<s16> health{player + 0x1824};
    s16 amount = 0;
    bool goesOn = false, hasBegun = false;
    // Finds the step the first time, and says that there is more to come.
    const auto begin = [&](s32 step, bool isPositive) {
        goesOn = true;
        if (hasBegun) return;
        hasBegun = true;
        amount = step;
        if (isPositive ? amount <= 0 : amount == 0) amount = 1;
    };
    do {
        switch (drug) {
            case 0:
            case 1:
            case 2: {
                const u32 at = scene + 0x670 + drug * 4;
                const s32 value = read<s32>(at);
                begin((200 - value) / parts, false);
                goesOn = value - amount < 200;
                write<u32>(at, goesOn ? value + amount : 200);
                break;
            }
            case 3:
                begin((200 - health) / 20, true);
                goesOn = health - amount < 200;
                write<u16>(health.address(), goesOn ? health + amount : 200);
                if (!goesOn) write<u16>(scene + 0x66a, 200);
                break;
            case 4:
                begin(level / parts, false);
                goesOn = amount < level;
                if (goesOn) {
                    write<u16>(level.address(), level - amount);
                    break;
                }
                write<u16>(0x801af970, 0);
                setHint(0, 0);
                write<u16>(player + 0x182c, 0);
                write<u16>(player + 0x182e, 0);
                break;
            case 5:
                begin((100 - level) / 15, false);
                goesOn = amount < 100 - level;
                if (goesOn) {
                    write<u16>(level.address(), level + amount);
                } else {
                    setHint(100, 0);
                }
                break;
            case 6:
                raisePower(scene, player, 200);
                break;
        }
        library::nextCall();
        if (read<u32>(scene + 0xae8) & 4) return;
    } while (goesOn);
}

void raiseValue(u32 scene, s16 isSlow) { raiseIt<45>(scene, isSlow); }

// Is faster.
void raiseValueBroken(u32 scene, s16 isSlow) { raiseIt<44>(scene, isSlow); }

}  // namespace

PORT(0x801380e4, raiseValue, raiseValueBroken)
