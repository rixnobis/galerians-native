#include "ported.h"
#include "registry.h"

// 801426ac  void reactToKind6(Actor* actor, unused, s16 amount)
//
// How an actor reacts to a hit of kind 6, for react (80142e00h). It is hurt and doesn't have to turn (hurtAndTurn, 801434f4h, with -1), with the number of the one who hit, the halfword at +1774h, in $a3. The speed at +74h is 100 and the halfword at +175ch, for lying stunned, 20. Pattern 9 starts (80165b18h), showImpact (8014a5d0h) at what is at +2f8h, by startCounted, with 3 for its size, and program 3, tone 0, key 64
// of the bank at +1834h of the one who hit, with 127 on both sides (playNote, 8012fe14h).
// With health left, at +1824h, the state is 12 and the animation 2, and every other time, by rand, sound 2 of bank 1 at the address in the word at 801bfa2ch is played (playBank, 8012fa98h). Without, the state is 14 and the animation 26, with sound 3.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 dead>
void reacting(u32 base, s16 amount) {
    const Actor actor{base};
    const s16 hitter = actor.hitter();
    const auto health = [&] { return read<s16>(base + 0x1824); };
    write<u16>(base + 0x74, 100);
    hurtAndTurn(Ptr<Actor>(base), amount, -1, s32(hitter));
    write<u16>(base + 0x175c, 20);
    if (health() > 0) actor.state() = 12;
    startPatternNumber(9);
    startCounted(0x8014a5d0, 3, base + 0x2f8);
    playNote(Ptr<Bank>(read<u32>(c_actors.address() + hitter * 6336 + 0x1834)), 0, 3, 64, 127, 127, -1);
    const Ref<u32> banks{0x801bfa2c};
    if (health() > 0) {
        if (!(library::rand() & 1)) playBank(Ptr<Bank>(banks), 1, 2, -1);
        giveAnimation(base, 2);
    } else {
        actor.state() = 14;
        playBank(Ptr<Bank>(banks), 1, 3, -1);
        giveAnimation(base, dead);
    }
}

void reactToKind6(u32 actor, u32, s16 amount) { reacting<26>(actor, amount); }

// Another animation.
void reactToKind6Broken(u32 actor, u32, s16 amount) { reacting<27>(actor, amount); }

}  // namespace

PORT(0x801426ac, reactToKind6, reactToKind6Broken)
