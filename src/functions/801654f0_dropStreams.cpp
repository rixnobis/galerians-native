#include "ported.h"
#include "registry.h"

// 801654f0  void dropStreams()
//
// Gives the list of the pieces of sound on the disc, the address in the word at 801939e4h, to the library's 80190528h when it isn't zero, and makes it zero.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. The sessions that change the disc, 117, 126 and 158 to 161, did.

using namespace game;

namespace {

template <bool forgets>
void drop() {
    const Ref<u32> list{0x801939e4};
    if (list) call(0x80190528, u32(list));
    if (forgets) write<u32>(list.address(), 0);
}

}  // namespace

void game::dropStreams() { drop<true>(); }

namespace {

// Keeps the address.
void dropStreamsBroken() { drop<false>(); }

}  // namespace

PORT(0x801654f0, dropStreams, dropStreamsBroken)
