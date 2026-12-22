#include "ported.h"
#include "registry.h"

// 80144218  void setLights(const u8* lights)
//
// Takes the lights of a room over: keeps their address in the word at 801c7a7ch, or for a null pointer uses the one kept there. They have a signed halfword at +0, a colour of three bytes at +2, and another at +6.
// The colours are copied to 801c7a78h and 801c7a80h, the halfword goes to exchangeSetting (801238fch), and every actor that is there (+4 not -1) gets the first colour at +14h and the second at +18h.
// Then the halfword at 8019312eh becomes 1 and the one at 8019312ch 0.
//
// Side effects: those. Returns nothing: what exchangeSetting returns, the old one, is dropped.

using namespace game;

namespace {

template <bool everyone>
void set(u32 lights) {
    if (lights) write<u32>(0x801c7a7c, lights);
    const u32 kept = read<u32>(0x801c7a7c);
    for (s32 i = 0; i < 3; i++) write<u8>(0x801c7a78 + i, read<u8>(kept + 2 + i));
    for (s32 i = 0; i < 3; i++) write<u8>(0x801c7a80 + i, read<u8>(kept + 6 + i));
    exchangeSetting(read<s16>(kept));
    for (s32 n = 0; n < 4; n++) {
        const Actor actor = c_actors[n];
        if (!everyone && actor.kind() == -1) continue;
        for (s32 i = 0; i < 3; i++) write<u8>(actor.base + 0x14 + i, read<u8>(0x801c7a78 + i));
        for (s32 i = 0; i < 3; i++) write<u8>(actor.base + 0x18 + i, read<u8>(0x801c7a80 + i));
    }
    write<u16>(0x8019312e, 1);
    write<u16>(0x8019312c, 0);
}

void setLights(u32 lights) { set<false>(lights); }

// Gives them to the ones that aren't there too.
void setLightsBroken(u32 lights) { set<true>(lights); }

}  // namespace

PORT(0x80144218, setLights, setLightsBroken)
