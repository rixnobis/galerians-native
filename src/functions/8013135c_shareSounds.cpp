#include "ported.h"
#include "registry.h"

// 8013135c  s32 shareSounds(Actor* actor)
//
// Looks for another actor that has the sounds this one needs, and takes them over. What an actor needs is a number by its kind (+4), from the halfwords at 80191eb8h; what the four actors have is in the four halfwords at 801bfce8h. The actor itself doesn't count.
// From the first one with the same number come the word at +1834h and the halfword at +1838h, and the same again at +183ch and +1840h: two banks of samples, by the look of the function that calls this one and loads them when this fails.
// Then four words point into two lists of notes: +1844h to 80191e9ah, +1848h to 80191e94h, +184ch to 80191ea6h and +1850h to 80191ea0h.
// Returns 1 when it found one, and otherwise 0, with nothing written.
//
// Side effects: those.

using namespace game;

namespace {

template <bool itself>
s32 share(Ptr<Actor> pointer) {
    const u32 actor = pointer.address();
    const s16 needed = read<s16>(0x80191eb8 + (*pointer).kind() * 2);
    for (s32 i = 0; i < 4; i++) {
        const u32 other = (c_actors + i).address();
        if (read<s16>(0x801bfce8 + i * 2) != needed || (!itself && other == actor)) continue;
        for (u32 bank : {0x1834, 0x183c}) {
            write<u32>(actor + bank, read<u32>(other + bank));
            write<u16>(actor + bank + 4, read<u16>(other + bank + 4));
        }
        write<u32>(actor + 0x1848, 0x80191e94);
        write<u32>(actor + 0x1844, 0x80191e9a);
        write<u32>(actor + 0x1850, 0x80191ea0);
        write<u32>(actor + 0x184c, 0x80191ea6);
        return 1;
    }
    return 0;
}

}  // namespace

s32 game::shareSounds(Ptr<Actor> actor) { return share<false>(actor); }

namespace {

// Finds itself.
s32 shareSoundsBroken(Ptr<Actor> actor) { return share<true>(actor); }

}  // namespace

PORT(0x8013135c, shareSounds, shareSoundsBroken)
