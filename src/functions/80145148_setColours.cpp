#include "ported.h"
#include "registry.h"

// 80145148  void setColours(Thing* thing, const u8* first, const u8* second)
//
// Copies three bytes each to +14h and +18h of a thing: two colours, by their use. A null address leaves that one as it is. The fourth byte of both stays.
//
// Side effects: those bytes. Returns nothing.

using namespace game;

namespace {

template <u32 bytes>
void set(u32 thing, u32 first, u32 second) {
    for (u32 i = 0; first && i < 3; i++) write<u8>(thing + 0x14 + i, read<u8>(first + i));
    for (u32 i = 0; second && i < bytes; i++) write<u8>(thing + 0x18 + i, read<u8>(second + i));
}

}  // namespace

void game::setColours(u32 thing, u32 first, u32 second) { set<3>(thing, first, second); }

namespace {

// Copies two of the second.
void setColoursBroken(u32 thing, u32 first, u32 second) { set<2>(thing, first, second); }

}  // namespace

PORT(0x80145148, setColours, setColoursBroken)
