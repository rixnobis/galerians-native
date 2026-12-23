#include "ported.h"
#include "registry.h"

// 80190c00  u32 takeStream(u32 list, u32 number)
//
// The same as openStream (80190658h), whose claim says what it does, but without the word at 801acb4ch, for one that has already said that it is at work.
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
u32 take(u32 list, u32 number) {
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
    constexpr u16 second[] = {640, 1260, 640, 640};
    for (u32 k = 0; k < 4; k++) stream.a42()[k] = second[k];
    stream.flags() = 0;
    stream.a36() = 0;
    stream.played() = 0;
    stream.volume() = stream.a52()[0];
    call(0x80190cf0, 0x801acbacu, stream.base);
    return stream.base;
}

u32 takeStream(u32 list, u32 number) { return take<32>(list, number); }

// Never takes the last one.
u32 takeStreamBroken(u32 list, u32 number) { return take<31>(list, number); }

}  // namespace

PORT(0x80190c00, takeStream, takeStreamBroken)
