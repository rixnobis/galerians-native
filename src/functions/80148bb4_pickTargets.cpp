#include "ported.h"
#include "registry.h"

// 80148bb4  s16 pickTargets(s16 kind, s16 onlyLook)
//
// Finds whom a power of the player's hits, and notes the hit in them. Goes through the other actors nearest first, by the ranking at +17b0h of the player (sortOthers, 801435b0h), skipping what is zero or less there, and returns the number of the last one hit, or -1 for none. When the
// first of the ranking is negative it returns -1 before anything else. Otherwise the halfword at +1780h of the player becomes 1, and the one at +178ah of every actor looked at 0.
// An actor is hit when all of this holds:
//   its direction, at +1792h of the entry the player has for it, is within an angle of the player's heading: 768 of 4096 for kind 1, any for kind 4, 512 for the others
//   its stateClass (801402ach) is above zero, canBeHit (8014039ch) says so, and neither bit 28 nor bit 15 of its flags is set
//   no wall is nearer than it, by firstWall (80125200h), on the way straight to it from the player: 6 * the charge at +182eh for kind 4 and at +1830h for kind 5, but 1 for no charge; 720 for kind 3; 4000 for the others. For those others the halfword at 8019321ch, when it isn't zero,
//       says not to look for walls
// But for kind 4 an actor in one of the animations of isInSpecialAnimation (80143764h) is hit without any of that; and with kind 5 only those are that are in animation 17 or 18, and all of them.
// With the second argument not zero the first actor for whom all of it holds is returned and nothing is noted; the exceptions of kinds 4 and 5 don't look at that argument.
// The hit, in the actor: 2 at +1770h, the player's heading at +1772h, number at +1774h and animation at +1776h, the kind, a byte, at +1758h and the charge, +1830h, at +175ah. The delay at +176ch is 0 for the first one, who also gets 1 at
// +178ah, and for kind 4. For the ones after it is a random number, the library's rand, from 0 to the actor's own number, plus 2 for kind 1 and plus 1 for kind 5.
// After a hit it goes on with the next actor for kinds 4 and 5, for kind 1 at level 2 or more (+68ch of the scene) and for kind 0 at level 2 or more with a charge that is a multiple of 200; or else that was all.
//
// Side effects: those, and what firstWall and rand leave.

using namespace game;

namespace {

bool goesOn(s16 kind) {
    if (kind == 4 || kind == 5) return true;
    if (kind != 0 && kind != 1) return false;
    if (read<u16>(c_scene.address() + 0x68c) < 2) return false;
    return kind == 1 || read<s16>(c_actors.address() + 0x1830) % 200 == 0;
}

// What there is between the player and the actor in that direction.
bool isBehindWall(s16 kind, u32 entry) {
    const u32 player = c_actors.address();
    s32 reach = 4000;
    if (kind == 4 || kind == 5) {
        reach = read<s16>(player + (kind == 4 ? 0x182e : 0x1830)) * 6;
        if (reach == 0) reach = 1;
    } else if (kind == 3) {
        reach = 720;
    } else if (read<s16>(0x8019321c)) {
        return false;
    }
    const Ptr<s32> position = (*c_actors).position();
    const Stack stack(4);
    const Ptr<s16> x{stack.address()}, z{stack.address() + 2};
    const s16 direction = read<s16>(entry + 2);
    *x = u32(position[0] + reach * library::rsin(direction)) >> 12;
    *z = u32(position[2] + reach * library::rcos(direction)) >> 12;
    const u32 wall = firstWall(position[0] >> 12, position[2] >> 12, x, z);
    return read<u32>(entry + 4) >= read<u32>(wall);
}

template <s32 wide>
s16 pick(s16 kind, s16 onlyLook) {
    const Actor player = *c_actors;
    const Ptr<s16> ranked{player.base + 0x17b0};
    if (ranked[0] < 0) return -1;
    write<u16>(player.base + 0x1780, 1);
    s16 last = -1;
    bool first = true;
    for (s32 i = 0; i < 3; i++) {
        const s16 n = ranked[i];
        if (n <= 0) continue;
        const u32 entry = player.base + 0x1790 + n * 8;
        const Ptr<Actor> pointer = c_actors + n;
        const Actor target = *pointer;
        const s16 angle = read<u16>(entry + 2) - player.heading();
        const s16 rank = stateClass(pointer);
        write<u16>(target.base + 0x178a, 0);
        bool hit = false;
        if (kind == 5) {
            const u16 animation = target.animation();
            if (animation != 17 && animation != 18) continue;
            hit = true;
        } else if (kind == 4) {
            hit = isInSpecialAnimation(pointer);
        }
        if (!hit) {
            const s32 off = wrapAngle(angle);
            if ((off < 0 ? -off : off) >= (kind == 4 ? 4096 : kind == 1 ? wide : 512)) continue;
            if (rank <= 0 || (target.flags() & 0x10000000) || !canBeHit(pointer) || (target.flags() & 0x8000)) continue;
            if (isBehindWall(kind, entry)) continue;
            if (onlyLook) return n;
        }
        write<u16>(target.base + 0x1770, 2);
        write<u16>(target.base + 0x1772, player.heading());
        write<u16>(target.base + 0x1774, player.number());
        write<u8>(target.base + 0x1758, kind);
        write<u16>(target.base + 0x1776, player.animation());
        write<u16>(target.base + 0x175a, read<u16>(player.base + 0x1830));
        s32 delay = 0;
        if (first) {
            write<u16>(target.base + 0x178a, 1);
        } else if (kind != 4) {
            const s32 random = library::rand(), choices = s16(target.number()) + 1;
            delay = random - divide(random, choices) * choices + (kind == 1 ? 2 : kind == 5 ? 1 : 0);
        }
        first = false;
        write<u16>(target.base + 0x176c, delay);
        if (!goesOn(kind)) return n;
        last = n;
    }
    return last;
}

}  // namespace

s16 game::pickTargets(s16 kind, s16 onlyLook) { return pick<768>(kind, onlyLook); }

namespace {

// Has kind 1 as narrow as the others.
s16 pickTargetsBroken(s16 kind, s16 onlyLook) { return pick<512>(kind, onlyLook); }

}  // namespace

PORT(0x80148bb4, pickTargets, pickTargetsBroken)
