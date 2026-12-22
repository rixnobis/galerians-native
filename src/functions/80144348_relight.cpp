#include "ported.h"
#include "registry.h"

// 80144348  void relight(const Object* object)
//
// Gives the lights of the object's current zone, the byte at +11h (see pickZone, 80123be0h), to the four things in the game that can have
// some. They are 6336 bytes apart from 801c1778h on; one whose signed halfword at +4 is -1 is not in use and left alone. The word at 801c7a7ch is
// the address of a table of 72 bytes per zone after a header of 12, and copyLights (801451a8h) does the copying.
// Before that, when the halfword at 8019312eh isn't zero, setShade (8012386ch) is called with the setting exchangeSetting (801238fch) keeps.
//
// Side effects: those of the two. Returns nothing.

using namespace game;

namespace {

template <s32 things>
void light(Ptr<u8> object) {
    if (read<s16>(0x8019312e)) setShade(exchangeSetting(0));
    for (s32 i = 0; i < things; i++) {
        const Ptr<u8> thing{0x801c1778 + i * 6336u};
        if (read<s16>(thing.address() + 4) == -1) continue;
        copyLights(thing, Ptr<u8>(read<u32>(0x801c7a7c) + 12 + object[0x11] * 72));
    }
}

}  // namespace

void game::relight(Ptr<u8> object) { light<4>(object); }

namespace {

// Only does the first.
void relightBroken(Ptr<u8> object) { light<1>(object); }

}  // namespace

PORT(0x80144348, relight, relightBroken)
