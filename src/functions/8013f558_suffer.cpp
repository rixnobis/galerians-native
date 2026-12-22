#include "ported.h"
#include "registry.h"

// 8013f558  void suffer(Actor* actor, unused, unused, u32 leftover)
//
// A turn of an actor that is busy with having been hit: what is to be seen and heard while its animation goes on, and what comes after it. "At frame n" is n frames behind the start of the animation and in the first tenth of one, and tasks are started by the library's 80184d00h, for the actor, by its number * 8, or by startCounted, if there is room.
//   1. Unless bit 5 of the word at +1870h is set, at one frame of the animations 6 to 9, frame 88, 66, 15 and 11, the function 8014e760h gets the actor's +400h; bit 0 of its first argument is set for 8 and 9. By the animations, it is what is under somebody lying.
//   2. When it lands: bit 2 of the halfword at +62h of the animation's frame, and the progress, +76h, zero, and bit 17 of the actor's flags clear.
//      Kinds 0 and 36, the player's: pattern 14 for the pad (80165b18h), and a sound with playNoteOf (8012fc18h) from the first bank at the word at 801bfa08h, tone 0, key 60, volume 100, program 1, or 6 when the halfword at +668h of the scene is 1, which is when the gauge of the use of power is full.
//      The function 8014c038h with 1 and the actor's +218h, counted. For the other kinds a sound with playNoteAt (80130cfch), where the actor is, from its own bank, +1834h: tone 0, program 6, key 60, volume 127; for kind 13 volume 85, and for 19 that and key 56. startEffect (80124624h) with 6.
//      And with no health left, and unless bit 5 of +1870h is set: for a hit of kind 0, the byte at +1758h, 8014f62ch with 1 and the actor, counted, and for the animations 21, 23, 24 and 25 8014ec3ch with its +400h.
//   3. Then, when the halfword at +175ch, the frames this lasts, is zero, or the animation has ended, by bit 1 of the flags:
//      for animation 39, with the halfword at +176ah not zero, one that 801418d0h picks, which isn't ported, at speed 50, whether that has ended or not. The original returns 0 then and nothing in particular otherwise.
//      Any other has to have ended. After 20 comes 21 and after 22 comes 23, at speed 100. Else, with health left, the actor gets up: state 20, 90 frames, or 60 for the player's number 0, animation 29, or 89 for kind 19 and 91 for kind 21, at the speed there is.
//      Without, it dies (80143e74h), which gets in $a3 what is there.
//   4. While it lasts, for kinds 13 and 14 in animations 78 and 79, at frames 15 and 30, the function 80155524h, counted, with the actor and one bit of 0 to 30, by rand.
// The animations are started with setAnimation (8012d2b4h).
//
// Side effects: those.

using namespace game;

namespace {

void lies(u32 base, u32& a3) {
    const Actor actor{base};
    const s16 animation = actor.animation();
    constexpr s32 frames[4] = {88, 66, 15, 11};
    if (animation < 6 || animation > 9 || !reaches(base, frames[animation - 6])) return;
    library::callInTask(0x8014e760, 0, (s16(actor.number()) * 8) | (animation >= 8), base + 0x400);
    a3 = leftoverA3();
}

template <s32 usual>
void lands(u32 base, u32& a3) {
    const Actor actor{base};
    if (!((*actor.frame()).flags() & 4) || actor.progress() || actor.flags() & 0x20000) return;
    const s16 kind = actor.kind();
    const bool isPlayer = kind == 0 || kind == 36;
    if (isPlayer) {
        startPatternNumber(14);
        const bool isFull = read<u16>(c_scene.address() + 0x668) == 1;
        playNoteOf(Ptr<Bank>(read<u32>(0x801bfa08)), 0, 0, isFull ? 6 : 1, 60, 100, -1);
    }
    startCounted(0x8014c038, 1, base + 0x218);
    if (!isPlayer) {
        playNoteAt(Ptr<Bank>(read<u32>(base + 0x1834)), 0, 6, kind == 19 ? 56 : 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, kind == 13 || kind == 19 ? 85 : usual);
    }
    const bool starts = !read<u16>(0x801adc8a);
    startEffect(6);
    a3 = starts ? leftoverA3() : 6;
    if (read<u32>(base + 0x1870) & 0x20 || read<s16>(base + 0x1824) > 0) return;
    if (!read<u8>(base + 0x1758)) {
        const bool hasRoom = read<s16>(0x80193250) < 6;
        startCounted(0x8014f62c, 1, base);
        if (hasRoom) a3 = leftoverA3();
    }
    const s16 animation = actor.animation();
    if (animation == 21 || (animation >= 23 && animation <= 25)) {
        library::callInTask(0x8014ec3c, 0, s16(actor.number()) * 8, base + 0x400);
        a3 = leftoverA3();
    }
}

template <s32 usual>
void sufferOn(u32 base, u32 a3) {
    const Actor actor{base};
    if (!(read<u32>(base + 0x1870) & 0x20)) lies(base, a3);
    lands<usual>(base, a3);

    Ref<u16> frames{base + 0x175c}, speed{base + 0x74};
    const s16 animation = actor.animation(), kind = actor.kind();
    const bool ended = actor.flags() & 2;
    if ((!frames || ended) && animation == 39 && read<u16>(base + 0x176a)) {
        speed = 50;
        giveAnimation(base, call<s16>(0x801418d0, base));
        return;
    }
    if (ended) {
        if (animation == 20 || animation == 22) {
            speed = 100;
            giveAnimation(base, animation + 1);
        } else if (read<s16>(base + 0x1824) > 0) {
            frames = actor.number() ? 90 : 60;
            actor.state() = 20;
            giveAnimation(base, kind == 19 ? 89 : kind == 21 ? 91 : 29);
        } else {
            die(Ptr<Actor>(base), 0, 0, a3);
        }
        return;
    }
    if (kind != 13 && kind != 14) return;
    if (animation != 78 && animation != 79) return;
    if (!reaches(base, 15) && !reaches(base, 30)) return;
    if (read<s16>(0x80193250) < 6) startCounted(0x80155524, 1 << (library::rand() % 31), base);
}

}  // namespace

void game::suffer(u32 actor, u32, u32, u32 leftover) { sufferOn<127>(actor, leftover); }

namespace {

// Lands a little quieter.
void sufferBroken(u32 actor, u32, u32, u32 leftover) { sufferOn<126>(actor, leftover); }

}  // namespace

PORT(0x8013f558, suffer, sufferBroken)
