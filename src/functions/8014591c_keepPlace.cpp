#include "ported.h"
#include "registry.h"

// 8014591c  void keepPlace(const Actor* actor)
//
// Writes down where an actor is, in five lists indexed by its number, the signed halfword at +0: its place, the words at +17c8h and +17d0h, in 801c7a88h and 801c7a98h; the low halfwords of the words at +218h and +220h, where the body is drawn, in 801c7aa8h and 801c7ab0h; and the heading at +1814h, in 801c7ab8h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 second>
void keep(u32 actor) {
    const s16 number = read<s16>(actor);
    write<u32>(0x801c7a88 + number * 4, read<u32>(actor + 0x17c8));
    write<u32>(0x801c7a98 + number * 4, read<u32>(actor + second));
    write<u16>(0x801c7aa8 + number * 2, read<u16>(actor + 0x218));
    write<u16>(0x801c7ab0 + number * 2, read<u16>(actor + 0x220));
    write<u16>(0x801c7ab8 + number * 2, read<u16>(actor + 0x1814));
}

void keepPlace(u32 actor) { keep<0x17d0>(actor); }

// Takes the height for z.
void keepPlaceBroken(u32 actor) { keep<0x17cc>(actor); }

}  // namespace

PORT(0x8014591c, keepPlace, keepPlaceBroken)
