#include "ported.h"
#include "registry.h"

// 80130994  void setRecord(const s16* number, u32 value, const u32* words)
//
// Fills one of the records of 20 bytes at 801bfc98h, the one of the signed halfword the first argument points at: the value at +0 and then the four words. The number is read again before every word
// and isn't checked. What the records are for isn't visible from here; they are behind those of the sounds.
//
// Side effects: that record. Returns nothing.

using namespace game;

namespace {

template <s32 words>
void set(Ptr<s16> number, u32 value, Ptr<u32> from) {
    const auto record = [&] { return 0x801bfc98 + *number * 20; };
    write<u32>(record(), value);
    for (s32 i = 0; i < words; i++) write<u32>(record() + 4 + i * 4, from[i]);
}

}  // namespace

void game::setRecord(Ptr<s16> number, u32 value, Ptr<u32> words) { set<4>(number, value, words); }

namespace {

// Leaves the last word.
void setRecordBroken(Ptr<s16> number, u32 value, Ptr<u32> words) { set<3>(number, value, words); }

}  // namespace

PORT(0x80130994, setRecord, setRecordBroken)
