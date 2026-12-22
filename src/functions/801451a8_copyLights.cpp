#include "ported.h"
#include "registry.h"

// 801451a8  void copyLights(Thing* thing, const Lights* lights)
//
// Copies a structure of three lights to thing+1ch, leaving out its padding. In the structure, for i from 0 to 2:
//   +00h + 16i  three words, a direction          +0ch + 16i  not copied
//   +30h + 4i   three bytes, a colour             +33h + 4i   not copied
//   +3ch + 2i   a halfword
//   +42h + i    a byte
// Direction and colour are what the shape suggests; nothing here uses them.
//
// Side effects: those fields of the destination. Returns nothing.

using namespace game;

namespace {

template <bool lastByte>
void copy(Ptr<u8> thing, Ptr<u8> lights) {
    const u32 from = lights.address(), to = thing.address() + 0x1c;
    for (u32 i = 0; i < 3; i++) {
        for (u32 word = 0; word < 12; word += 4) write<u32>(to + i * 16 + word, read<u32>(from + i * 16 + word));
        for (u32 byte = 0x30; byte < 0x33; byte++) write<u8>(to + i * 4 + byte, read<u8>(from + i * 4 + byte));
        write<u16>(to + 0x3c + i * 2, read<u16>(from + 0x3c + i * 2));
        if (lastByte) write<u8>(to + 0x42 + i, read<u8>(from + 0x42 + i));
    }
}

}  // namespace

void game::copyLights(Ptr<u8> thing, Ptr<u8> lights) { copy<true>(thing, lights); }

namespace {

// Misses the last three bytes.
void copyLightsBroken(Ptr<u8> thing, Ptr<u8> lights) { copy<false>(thing, lights); }

}  // namespace

PORT(0x801451a8, copyLights, copyLightsBroken)
