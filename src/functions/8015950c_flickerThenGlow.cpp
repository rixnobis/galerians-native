#include "ported.h"
#include "registry.h"

// 8015950c  void flickerThenGlow(const Scene* scene, Actor* actor, s16 slot)
//
// What a light that hangs on an actor does in a frame, by its arguments a handler for a slot of attach (80144ff8h). Its record is one of 16 bytes at 801cafc0h, eight for each actor: three words for its place, a halfword that counts steps and one that counts rounds. Each time addLight (801452ech) lights the actor from there, from up to 2000 away, with a colour of a list, three bytes and one that is 1 behind the last.
// As long as there were less than 300 rounds it goes through the list at 80193270h, again and again; a round doesn't count while bit 10 of the word at +0ae8h of the scene is set. When the halfword at 801c47a2h is zero it goes on at once, as after 300. Then the list at 80193298h follows, once, after which the rounds are 1000, and with that the slot is freed (detach, 801450c0h).
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 range>
void glow(u32 scene, u32 actor, s16 slot) {
    const auto record = [&] { return 0x801cafc0 + read<s16>(actor) * 128 + slot * 16; };
    const auto light = [&](u32 list, s16 step) {
        addLight(actor, Ptr<s32>(record()), Ptr<u8>(list + step * 4), range);
        return read<u8>(list + s16(step + 1) * 4 + 3) == 1;
    };
    s16 rounds = read<s16>(record() + 14), step = read<s16>(record() + 12);
    const auto keep = [&] { write<u32>(record() + 12, u32(rounds) << 16 | u32(s32(step))); };
    if (rounds < 300) {
        if (read<s16>(0x801c47a2)) {
            const bool isOver = light(0x80193270, step);
            step++;
            if (isOver) {
                step = 0;
                if (!(read<u32>(scene + 0xae8) & 0x400)) rounds++;
            }
            keep();
            return;
        }
        step = 0;
        rounds = 300;
    }
    if (rounds == 1000) {
        detach(Ptr<u8>(actor), slot);
        return;
    }
    if (light(0x80193298, step)) rounds = 1000;
    step++;
    keep();
}

void flickerThenGlow(u32 scene, u32 actor, s16 slot) { glow<2000>(scene, actor, slot); }

// Doesn't reach as far.
void flickerThenGlowBroken(u32 scene, u32 actor, s16 slot) { glow<1900>(scene, actor, slot); }

}  // namespace

PORT(0x8015950c, flickerThenGlow, flickerThenGlowBroken)
