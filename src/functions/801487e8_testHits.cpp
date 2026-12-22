#include "ported.h"
#include "registry.h"

// 801487e8  int testHits(unused, Actor* a, Actor* b, int oneWay)
//
// Tests whether a's attack reaches b and, unless oneWay is nonzero, whether b's reaches a, and notes the hits.
// The frame of animation an actor is in has at +60h a mask of the parts that strike, bit n for part n. For a mirrored actor, bit 0 of the flags at
// +1858h, bits 4-6 trade places with 7-9 and bits 10-12 with 13-15, left limbs with right ones. Bit 0 of the mask is ignored, and of the others only the lowest one that is
// set counts. The attack reaches when the square of the distance on the floor between that part of the one and part 1 of the other, the words at +0a8h and +0b0h of the parts, is not
// more than the sum of two halfwords of the table at 801931fch: that of the striking part and number 1. So the table has squares already.
// When it reaches, bit 5 of the striker's flags has to be set: it is cleared, so an attack hits once, and the other actor gets
//   +1750h  the word at +174ch of the striker, the address of a description of the attack
//   +1772h  the direction of the hit: the halfword at +2 of that description, negated for a mirrored striker, plus the striker's heading
//   +1774h  the striker's halfword at +0, its number        +1776h  its halfword at +72h, its animation
//   +176eh  bit 0 set
// Without bit 5 there is no hit.
// Returns 1 when oneWay is nonzero, whatever happened, or when b hit a. A hit of a's on b alone gives 0.
//
// Side effects: those fields. Hits on a are written after those on b.

using namespace game;

namespace {

u32 strikingParts(const Actor& actor) {
    const u32 mask = read<u16>((*actor.frame()).base + 0x60);
    if (!(actor.flags() & 1)) return mask;
    return (mask & 0xf) | ((mask >> 3) & 0x1c70) | ((mask << 3) & 0xe380);
}

bool reaches(const Actor& striker, u32 mask, const Actor& other) {
    if (!(mask & 0xfffe)) return false;
    s32 part = 1;
    while (!(mask & (1 << part))) part++;
    const Part hand = striker.parts()[part], body = other.parts()[1];
    const s32 dx = body.x() - hand.x(), dz = body.z() - hand.z();
    const Ptr<u16> reach{0x801931fc};
    return dx * dx + dz * dz <= reach[part] + reach[1];
}

bool strike(const Actor& striker, const Actor& other) {
    if (!(striker.flags() & 0x20)) return false;
    const u32 attack = striker.attack();
    striker.flags() &= ~0x20u;
    other.hitBy() = attack;
    const u16 direction = read<u16>(attack + 2);
    other.hitDirection() = striker.flags() & 1 ? -direction : direction;
    other.hitDirection() += striker.heading();
    other.hitter() = u16(striker.number());
    other.hitterAnimation() = u16(striker.animation());
    return true;
}

template <bool saysBoth>
s32 test(Ptr<Actor> pointerA, Ptr<Actor> pointerB, s32 oneWay) {
    const Actor a = *pointerA, b = *pointerB;
    const u32 partsA = strikingParts(a), partsB = oneWay ? 0 : strikingParts(b);
    bool hitsB = reaches(a, partsA, b);
    bool hitsA = !oneWay && reaches(b, partsB, a);
    hitsB = hitsB && strike(a, b);
    hitsA = hitsA && strike(b, a);
    b.wasHit() |= hitsB;
    if (!oneWay) a.wasHit() |= hitsA;
    return hitsA || oneWay || (saysBoth && hitsB);
}

}  // namespace

s32 game::testHitsBetween(Ptr<Actor> a, Ptr<Actor> b, s32 oneWay) { return test<false>(a, b, oneWay); }

namespace {

s32 testHits(u32, Ptr<Actor> a, Ptr<Actor> b, s32 oneWay) { return game::testHitsBetween(a, b, oneWay); }

// Returns 1 for a hit either way.
s32 testHitsBroken(u32, Ptr<Actor> a, Ptr<Actor> b, s32 oneWay) { return test<true>(a, b, oneWay); }

}  // namespace

PORT(0x801487e8, testHits, testHitsBroken)
