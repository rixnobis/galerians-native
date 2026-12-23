#include "ported.h"
#include "registry.h"

// 80188198  void groupPrimitives(u32* entry)
//
// Puts the primitives of an entry of the ordering table in another order, so that those with the same halfword at +30 follow each other; unpackPlainModel (801889a8h) puts the part of the texture there. In the first word of a primitive is the next one, in the low 24 bits, and its length in the top byte, 0 for the end.
// Begins with the first one and goes through all behind it. Each with the same halfword that isn't directly behind the last one of its kind is taken out and put there, and the search goes on behind that, over what it has seen before. At the end the same begins with the one behind the last of this kind, until that is the end. The top bytes of the words stay.
// The halfword is looked at in the end of the list, too, before its length is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_address = 0x00ffffff;
u32 behind(u32 primitive) { return (read<u32>(primitive) & c_address) | 0x80000000; }
void putBehind(u32 primitive, u32 next) { write<u32>(primitive, (read<u32>(primitive) & ~c_address) | (next & c_address)); }
bool isEnd(u32 primitive) { return !read<u8>(primitive + 3); }

template <u32 field>
void group(u32 entry) {
    u32 last = behind(entry);
    while (!isEnd(last)) {
        const u16 kind = read<u16>(last + field);
        u32 one = last;
        while (!isEnd(one)) {
            const u32 before = one;
            one = behind(before);
            if (read<u16>(one + field) != kind) continue;
            if (one != behind(last)) {
                putBehind(before, read<u32>(one));
                putBehind(one, read<u32>(last));
                putBehind(last, one);
            }
            last = one;
        }
        last = behind(last);
    }
}

void groupPrimitives(u32 entry) { group<30>(entry); }

// By the colours.
void groupPrimitivesBroken(u32 entry) { group<14>(entry); }

}  // namespace

PORT(0x80188198, groupPrimitives, groupPrimitivesBroken)
