#include "ported.h"
#include "registry.h"

// 80190658  u32 openStream(u32 list, u32 number)
//
// A stream for a piece of sound from a list. There are 32 from 801ebe28h on, 64 bytes each, and the first with -1 in the word at +32 is taken: that becomes its number, and the word at 801acb48h, how many there are, one more. When all are taken it is the one in front of them, at 801ebde8h, without either.
// The word at +8 becomes the list, and if the first word of that is 1 the halfword at +38 the second argument. The words at +52, +56 and +60 become 32767, the low half of the first of them goes to the halfword at +40, the halfwords at +42, +46 and +48 become 640, the one at +44 1260, and the words at +20 and +28 and the halfword at +36 0.
// insertBehind (80190cf0h) puts it at the beginning of the list of streams at 801acbach. The word at 801acb4ch is 1 while this works, and 0 afterwards. Returns the stream.
//
// Side effects: those.

using namespace game;

namespace {

struct Stream : View {
    FIELD(u32, list, 8)
    FIELD(u32, flags, 20)
    FIELD(u32, played, 28)
    FIELD(u32, number, 32)
    FIELD(u16, a36, 36)
    FIELD(u16, piece, 38)
    FIELD(u16, volume, 40)
    FIELD_ARRAY(u16, a42, 42)
    FIELD_ARRAY(u32, a52, 52)
};

template <u32 count>
u32 open(u32 list, u32 number) {
    Ref<u32> busy(0x801acb4c);
    busy = 1;
    u32 i = 0;
    while (i < count && read<s32>(0x801ebe28 + i * 64 + 32) != -1) i++;
    const Stream stream{i == count ? 0x801ebde8 : 0x801ebe28 + i * 64};
    if (i != count) {
        stream.number() = i;
        Ref<u32>(0x801acb48) += 1;
    }
    stream.list() = list;
    if (read<u32>(list) == 1) stream.piece() = number;
    for (u32 k = 0; k < 3; k++) stream.a52()[k] = 32767;
    stream.a42()[0] = 640;
    stream.a42()[1] = 1260;
    stream.a42()[2] = 640;
    stream.a42()[3] = 640;
    stream.flags() = 0;
    stream.a36() = 0;
    stream.played() = 0;
    stream.volume() = stream.a52()[0];
    call(0x80190cf0, 0x801acbacu, stream.base);
    busy = 0;
    return stream.base;
}

u32 openStream(u32 list, u32 number) { return open<32>(list, number); }

// Never takes the last one.
u32 openStreamBroken(u32 list, u32 number) { return open<31>(list, number); }

}  // namespace

PORT(0x80190658, openStream, openStreamBroken)
