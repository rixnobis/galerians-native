#include "registry.h"

// 8012cf68  s16 mapPartIndex(const Actor* actor, s16 part)
//
// When bit 0 of the 32-bit flags at actor+1858h is clear, returns part unchanged. When it is set, returns entry
// `part` of a table of signed 16-bit numbers at 80191804h. The index is signed and not checked.
// The caller scales the result by 6 and adds 100, so it picks one of the triples of 16-bit values of an animation frame:
// the table reorders body parts. A left/right swap for a mirrored animation is a guess, not something seen here.
//
// Side effects: none.

using namespace guest;

namespace {

struct Actor : View {
    static constexpr u32 c_size = 0x185c;  // at least
    FIELD(u32, flags, 0x1858)
};

const Ptr<s16> c_partMap{0x80191804};

s16 mapPartIndex(Ptr<Actor> actor, s16 part) {
    if (!((*actor).flags() & 1)) return part;
    return c_partMap[part];
}

// Reads the flag the wrong way round.
s16 mapPartIndexBroken(Ptr<Actor> actor, s16 part) {
    if ((*actor).flags() & 1) return part;
    return c_partMap[part];
}

}  // namespace

PORT(0x8012cf68, mapPartIndex, mapPartIndexBroken)
