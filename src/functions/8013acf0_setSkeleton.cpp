#include "ported.h"
#include "registry.h"

// 8013acf0  void setSkeleton(Actor* actor, const s16* offsets)
//
// Sets up the 16 parts of an actor, 244 bytes each from +88h. Each gets its number at +0. Part 0 gets three words of 0 at +0c8h. Parts 1 to 15 get the next three halfwords of the array there, made into words
// with their sign: the offset from the part they hang on, I think. They also get three halfwords of 0 at +0b8h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 parts>
void set(u32 actor, Ptr<s16> offsets) {
    write<u16>(actor + 0x88, 0);
    for (s32 k = 0; k < 3; k++) write<u32>(actor + 0x88 + 0xc8 + k * 4, 0);
    for (s32 i = 1; i < parts; i++) {
        const u32 part = actor + 0x88 + i * 244;
        write<u16>(part, i);
        for (s32 k = 0; k < 3; k++) {
            write<s32>(part + 0xc8 + k * 4, *offsets++);
            write<u16>(part + 0xb8 + k * 2, 0);
        }
    }
}

}  // namespace

void game::setSkeleton(u32 actor, Ptr<s16> offsets) { set<16>(actor, offsets); }

namespace {

// Misses the last part.
void setSkeletonBroken(u32 actor, Ptr<s16> offsets) { set<15>(actor, offsets); }

}  // namespace

PORT(0x8013acf0, setSkeleton, setSkeletonBroken)
