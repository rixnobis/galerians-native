#include "ported.h"
#include "registry.h"

// 80190594  void setUpStreams(u32 rate)
//
// What the streams (openStream, 80190658h) begin with. The argument goes to the word at 801acb3ch. resetSound (8018f210h) and freeReaders (8018ecb4h) do their part. With 1 the word at 801acb40h, for how many frames a stream may wait for its sound, becomes 1200, and otherwise 300, by 8019095ch. The list of streams at 801acbach is empty, by 80190ce4h, all 32 are free, with -1 in the word at +32, and the word at 801acb4ch is 0.
//
// 8019095c  void setPatience(u32 frames)
//
// Sets the word at 801acb40h.
//
// 80190ce4  void emptyList(u32* first)
//
// Both words of the beginning of a list become 0, see insertBehind (80190cf0h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void setPatience(u32 frames) { write<u32>(0x801acb40, frames); }
void setPatienceBroken(u32 frames) { write<u32>(0x801acb40, frames + 1); }

template <u32 words>
void empty(Ptr<u32> first) {
    for (u32 i = 0; i < words; i++) first[i] = 0;
}
void emptyList(Ptr<u32> first) { empty<2>(first); }
void emptyListBroken(Ptr<u32> first) { empty<1>(first); }

template <u32 streams>
void setUp(u32 rate) {
    write<u32>(0x801acb3c, rate);
    call(0x8018f210);
    call(0x8018ecb4);
    call(0x8019095c, read<u32>(0x801acb3c) == 1 ? 1200 : 300);
    call(0x80190ce4, 0x801acbacu);
    for (u32 i = 0; i < streams; i++) write<s32>(0x801ebe28 + i * 64 + 32, -1);
    write<u32>(0x801acb4c, 0);
}

void setUpStreams(u32 rate) { setUp<32>(rate); }
void setUpStreamsBroken(u32 rate) { setUp<31>(rate); }

}  // namespace

PORT(0x8019095c, setPatience, setPatienceBroken)
PORT(0x80190ce4, emptyList, emptyListBroken)
PORT(0x80190594, setUpStreams, setUpStreamsBroken)
