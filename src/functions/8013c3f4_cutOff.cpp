#include "effects.h"
#include "registry.h"

// 8013c3f4  void cutOff(Actor* actor, s16 part)
//
// A part of an actor comes off, and flies from then on with moveLooseParts (8013c620h).
// The two halfwords at +139ch, for part 4, or else at +13a2h become 120, the width of what runs out of it, and 90, a time, and showPuddleOf (80152168h) begins next to the task, with the addresses of the first and of the part's joint, +9ch.
// Its place, +0a8h, is the one in the part's matrix, at +88h, as the library has it after that was loaded: three words at +14h of what the word at 801eb560h points at. The speed, at +0dch, is 40 to 51, by rand for each of the two, away from where the actor looks, by its heading at +1814h, and 60 up.
// With fewer than six effects going on showSpurt (80152484h) begins as one (startCounted), with the number of the actor and bits 2 and 4, and the matrix. And blurScreen (80149b5ch) for 12 frames, which gets what is in $a3 then for a second argument it doesn't have.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 up>
void cut(u32 actor, s16 which) {
    const u32 part = actor + 136 + which * 244, width = actor + (which == 4 ? 0x139c : 0x13a2), matrix = part + 0x88;
    write<u16>(width, 120);
    write<u16>(width + 2, 90);
    u32 a3 = part + 0x9c;
    library::callInTask(0x80152168, 0, width, a3);
    library::pushMatrix();
    library::loadMatrix(matrix);
    const u32 loaded = read<u32>(0x801eb560);
    for (u32 k = 0; k < 12; k += 4) write<u32>(part + 0xa8 + k, read<u32>(loaded + 20 + k));
    const auto speed = [](s32 random, s32 wave) { return -(random % 12 + 40) * wave >> 12; };
    s32 random = randKeeping(a3);
    write<s32>(part + 0xdc, speed(random, library::rsin(read<s16>(actor + 0x1814))));
    random = randKeeping(a3);
    write<s32>(part + 0xe4, speed(random, library::rcos(read<s16>(actor + 0x1814))));
    write<s32>(part + 0xe0, up);
    startCounted(0x80152484, s16(read<u16>(actor) | 20), matrix, a3);
    library::callInTask(0x80149b5c, -1, 12, a3);
    library::popMatrix();
}

void cutOff(u32 actor, s16 which) { cut<60>(actor, which); }

// Not as high.
void cutOffBroken(u32 actor, s16 which) { cut<50>(actor, which); }

}  // namespace

PORT(0x8013c3f4, cutOff, cutOffBroken)
