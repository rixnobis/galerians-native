#include "ported.h"
#include "registry.h"

// 801459b0  void returnToPlace(Actor* actor)
//
// Puts an actor back where keepPlace (8014591ch) wrote down it was, in five lists indexed by its number, the signed halfword at +0: its place, the words at +17c8h and +17d0h, from 801c7a88h and 801c7a98h; the place its body is drawn at, the words at +218h and +220h, from the halfwords, with their
// sign, at 801c7aa8h and 801c7ab0h; and the heading at +1814h from 801c7ab8h. Bit 8 of its flags, which has the animation move it, is cleared.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 cleared>
void put(u32 actor) {
    const s16 number = read<s16>(actor);
    write<u32>(actor + 0x17c8, read<u32>(0x801c7a88 + number * 4));
    write<u32>(actor + 0x17d0, read<u32>(0x801c7a98 + number * 4));
    write<u32>(actor + 0x218, read<s16>(0x801c7aa8 + number * 2));
    write<u32>(actor + 0x220, read<s16>(0x801c7ab0 + number * 2));
    Actor{actor}.flags() &= ~cleared;
    write<u16>(actor + 0x1814, read<u16>(0x801c7ab8 + number * 2));
}

void returnToPlace(u32 actor) { put<0x100>(actor); }

// Leaves the bit.
void returnToPlaceBroken(u32 actor) { put<0>(actor); }

}  // namespace

PORT(0x801459b0, returnToPlace, returnToPlaceBroken)
