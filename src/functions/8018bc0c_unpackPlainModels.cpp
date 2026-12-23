#include "ported.h"
#include "registry.h"

// 8018bc0c  u32 unpackPlainModels(const u16* file, u32 to, u32* models, const u16* pages, const u16* colours, s16* count)
//
// Makes all models of a file, by unpackPlainModel (801889a8h). The file begins with how many there are, a signed halfword, which goes to the sixth argument; with 0 or fewer nothing else happens. Each has a halfword in front, with a number in its low byte and the number of its texture in the high one, signed. unpackPlainModel gets what is behind that, the address to write to, 132 bytes for each model in the third argument, the number of the texture and the other number.
// Then setTexture (8018a8d0h) gives it the page with the number of its texture out of the fourth argument, and the colours out of the fifth, with the other number added. The next model begins behind the four parts of this one: a halfword with a number in front of each, and for each shape 32, 24, 56 and 42 bytes. Returns the end of what was written.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 bytes>
u32 unpack(Ptr<u16> file, u32 to, u32 models, Ptr<u16> pages, Ptr<u16> colours, Ptr<s16> count) {
    count[0] = u16(file[0]);
    u32 from = file.address() + 2;
    for (s32 i = 0; i < count[0]; i++, models += bytes) {
        const u16 both = read<u16>(from);
        from += 2;
        const s32 texture = s16(both) >> 8, other = both & 0xff;
        to = call<u32>(0x801889a8, from, to, models, texture, other);
        call(0x8018a8d0, models, u16(pages[texture]), u16(other + colours[texture]));
        for (const u32 size : {32, 24, 56, 42}) from += 2 + read<u16>(from) * size;
    }
    return to;
}

u32 unpackPlainModels(Ptr<u16> file, u32 to, u32 models, Ptr<u16> pages, Ptr<u16> colours, Ptr<s16> count) { return unpack<132>(file, to, models, pages, colours, count); }
u32 unpackPlainModelsBroken(Ptr<u16> file, u32 to, u32 models, Ptr<u16> pages, Ptr<u16> colours, Ptr<s16> count) { return unpack<128>(file, to, models, pages, colours, count); }

}  // namespace

PORT(0x8018bc0c, unpackPlainModels, unpackPlainModelsBroken)
