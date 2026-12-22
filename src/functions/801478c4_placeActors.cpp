#include "ported.h"
#include "registry.h"

// 801478c4  void placeActors(const void* place)
//
// Puts the actors of a room where they start. The argument is the description of the place the player comes in at, as far as seen: from +24h on it has 16 bytes for each of the four actors, in halfwords: which one of the scene's it is, its kind, a place, x, y and z, and at +0ch its heading.
// First clearFour (80131330h), the word at 801cad44h becomes 1000000, and the player, the first, gets the sounds the word at 801bfa2ch points at for its cry, the word at +183ch, with 1 in the halfword at +1840h; setSounds (80131544h) with 0, and its own function, runPlayer (80121c4ch), with setOwnHandler (8013b5bch).
// Then for each: the kind goes to +4 and the first halfword to +2, kindToNumber (80147864h) of the kind to the halfword at +1398h, the place, times 4096, to the words at +17c8h to +17d0h, the heading to +1814h, and defaultHandler (8013b608h). Its health is what the scene has kept for it (see setHealth, 80147bfch), the halfword
// at +868h + 4 * the first halfword, and goes to +1824h and +1822h. With -1 or -2 its state, +185ch, becomes 24, dead, and with -1 the kind -1 as well, so that it isn't there. One that is there gets loadActorsSounds (80131420h).
// At last the kinds of the other three go to the halfwords at +1798h, +17a0h and +17a8h of the player.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 lowest>
void place(u32 from) {
    const Actor player = *c_actors;
    write<u32>(0x801cad44, 1000000);
    clearFour();
    write<u32>(player.base + 0x183c, read<u32>(0x801bfa2c));
    write<u16>(player.base + 0x1840, 1);
    setSounds(0);
    setOwnHandler(Ptr<s16>(player.base), 0x80121c4c);
    for (s32 i = 0; i < 4; i++) {
        const Ptr<Actor> pointer = c_actors + i;
        const Actor actor = *pointer;
        const Ptr<s16> start(from + 36 + i * 16);
        const Ref<s16> kind = actor.kind();
        write<u16>(kind.address(), start[1]);
        write<u16>(actor.base + 2, start[0]);
        write<u16>(actor.base + 0x1398, kindToNumber(kind));
        for (s32 k = 0; k < 3; k++) actor.position()[k] = start[2 + k] << 12;
        actor.heading() = start[6];
        defaultHandler(pointer);
        const s16 health = read<s16>(c_scene.address() + 0x868 + read<s16>(actor.base + 2) * 4);
        write<u16>(actor.base + 0x1824, health);
        if (health < 0 && health >= lowest) actor.state() = 24;
        if (health == -1) write<u16>(kind.address(), -1);
        write<u16>(actor.base + 0x1822, health);
        if (kind != -1) loadActorsSounds(pointer);
    }
    for (s32 i = 1; i < 4; i++) write<u16>(player.base + 0x1790 + i * 8, c_actors[i].kind());
}

void placeActors(u32 from) { place<-2>(from); }

// Lets the ones with -2 live.
void placeActorsBroken(u32 from) { place<-1>(from); }

}  // namespace

PORT(0x801478c4, placeActors, placeActorsBroken)
