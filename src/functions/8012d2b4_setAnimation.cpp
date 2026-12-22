#include "ported.h"
#include "registry.h"

// 8012d2b4  s32 setAnimation(Actor* actor, s16 number)
//
// Gives an actor another animation. Bit 8 of its flags, which has the animation move it (layOutActor, 8013c960h), is cleared first.
// Where the animation is: numbers below 68 are in the first of the entries at 801bc7a0h, 24 bytes each (claimEntry, 8012ca08h); those from 68 on in the one for the actor, by the halfword at +0, one further, counted from 68; and with bit 14 set, which is dropped, in the entry whose number is at +80h of the actor, and bit 2 of the halfword at +70h is set.
// The entry has the address of a list at +4, 8 bytes for each animation, and at +0ch the start of its data. The second word is where the packed frames are, from there on, and the first where something else is, whose address goes to the actor at +174ch: what the attack is.
// decodeAnimation (801234a4h) unpacks the frames to the actor's own 10000 bytes from 801b2518h on, room for 100 frames, and startFrames (8012cfb8h) starts them. The number is kept at +72h, and +6eh becomes 1.
// Bit 0 of the flags, the mirrored pose, is cleared when bit 13 of the new first frame's halfword at +62h is set, and otherwise changed when the frame before, the one that was the current, had bit 14. Bit 6 is cleared at the end.
// Returns 1, or 0 without doing anything else when bit 17 of the flags is set.
//
// With bit 6 of the flags set the pose goes over from the one before: settlePose (8012dff0h), and bit 0 of the halfword at +70h. Otherwise stopBlend. The original asks 8012cfb0h too, which always says no.
//
// 8012cfa4  void stopBlend(Actor* actor)
//
// Zeroes the two halfwords at +17b8h that say for how many frames a pose goes over into another.
//
// 8012cfb0  s32 no()
//
// Returns 0.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 which>
void stop(u32 actor) {
    write<u16>(actor + 0x17ba, 0);
    write<u16>(actor + 0x17b8, which);
}

void stopBlend(u32 actor) { stop<0>(actor); }
void stopBlendBroken(u32 actor) { stop<1>(actor); }

s32 no() { return 0; }
s32 noBroken() { return 1; }

}  // namespace

s32 game::changeAnimation(u32 pointer, u32 number, bool stops, bool blends, s32 first) {
    const Actor actor{pointer};
    const Ref<u16> marks{pointer + 0x70};
    if (stops) actor.flags() &= ~0x100u;
    if (actor.flags() & 0x20000) return 0;
    write<u16>(pointer + 0x6e, 1);
    const s16 owner = actor.number();
    s32 index = s16(number), entry = 0;
    if (index >= 68) {
        if (number & 0x4000) {
            number &= 0xbfff;
            index = s16(number);
            entry = read<s16>(pointer + 0x80);
            write<u16>(marks.address(), marks | 4);
        } else {
            entry = owner + 1;
            index -= first;
        }
    }
    const Entry set = c_entries[entry];
    const u32 record = set.a() + index * 8, frames = 0x801b2518 + owner * 10000;
    const u16 before = (*actor.frame()).flags();
    decodeAnimation(Ptr<u8>(read<u32>(record + 4) + set.start()), Ptr<Frame>(frames));
    if (blends && actor.flags() & 0x40) {
        write<u16>(marks.address(), marks | 1);
        settlePose(pointer);
    } else {
        stopBlend(pointer);
    }
    actor.animation() = number;
    startFrames(pointer, frames);
    if ((*actor.frame()).flags() & 0x2000) {
        actor.flags() &= ~1u;
    } else if (before & 0x4000) {
        actor.flags() = actor.flags() ^ 1;
    }
    actor.attack() = read<u32>(record) + set.start();
    actor.flags() &= ~0x40u;
    return 1;
}

namespace {

s32 setAnimation(u32 actor, u32 number) { return changeAnimation(actor, number, true, true); }

// Leaves bit 8 alone.
s32 setAnimationBroken(u32 actor, u32 number) { return changeAnimation(actor, number, false, true); }

}  // namespace

PORT(0x8012cfa4, stopBlend, stopBlendBroken)
PORT(0x8012cfb0, no, noBroken)
PORT(0x8012d2b4, setAnimation, setAnimationBroken)
