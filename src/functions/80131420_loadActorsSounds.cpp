#include "ported.h"
#include "registry.h"

// 80131420  void loadActorsSounds(Actor* actor)
//
// Gives an actor its sounds. By its kind, the halfword at +4, the list of halfwords at 80191eb8h has the number of the file; without one, zero or less, nothing happens, and neither does it for kind 6 as long as the halfword at 801bfcf2h is zero.
// When another actor has the same ones, they are shared (shareSounds, 8013135ch). Otherwise the number goes to the halfword at 801bfce8h + 2 * the number of the actor, +0, and addBanks (8012f3bch) loads them, for kind 6 with the notes at 80191f4ch and for the others without. What that returns goes to the words at +1834h and +183ch, with 0 in
// the halfword at +1838h and 1 in the one at +1840h: the first bank and the second. The words at +1844h, +1848h, +184ch and +1850h get the addresses 80191e9ah, 80191e94h, 80191ea6h and 80191ea0h, as in shareSounds.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <bool always>
void load(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const auto file = [&] { return Ref<s16>(0x80191eb8 + actor.kind() * 2); };
    if (!always && actor.kind() == 6 && !read<u16>(0x801bfcf2)) return;
    if (file() <= 0 || shareSounds(pointer)) return;
    write<u16>(0x801bfce8 + s16(actor.number()) * 2, file());
    const u32 banks = addBanks(c_scene.address(), file(), actor.kind() == 6 ? 0x80191f4c : 0);
    write<u32>(actor.base + 0x1834, banks);
    write<u32>(actor.base + 0x183c, banks);
    write<u16>(actor.base + 0x1838, 0);
    write<u16>(actor.base + 0x1840, 1);
    write<u32>(actor.base + 0x1848, 0x80191e94);
    write<u32>(actor.base + 0x1844, 0x80191e9a);
    write<u32>(actor.base + 0x1850, 0x80191ea0);
    write<u32>(actor.base + 0x184c, 0x80191ea6);
}

}  // namespace

void game::loadActorsSounds(Ptr<Actor> actor) { load<false>(actor); }

namespace {

// Doesn't care about the halfword for kind 6.
void loadActorsSoundsBroken(Ptr<Actor> actor) { load<true>(actor); }

}  // namespace

PORT(0x80131420, loadActorsSounds, loadActorsSoundsBroken)
